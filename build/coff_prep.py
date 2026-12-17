#!/usr/bin/env python3
"""Minimal DJGPP COFF build helper: split, trim, alignfix, place, and archive extract."""
from __future__ import annotations

import argparse
import re
import struct
import sys
from pathlib import Path

COFF_HDR = "<HHIIIHH"
SECT_HDR = "<8sIIIIIIHHI"
SYM = "<8sIhHBB"
RELO = "<IIH"
RELO_SIZE = 10

R_PCRLONG = 0x0014
C_EXT = 2
C_STAT = 3
C_LABEL = 6
ABSFLAGS = 0x20
FILL_BYTE = 0xCC

OLD_STAMP = b"Oct 31 1996 19:13:19"
NEW_STAMP = b"Oct  5 1996 21:05:07"


class CoffObj:
    def __init__(self, path: Path):
        self.path = Path(path)
        self.data = self.path.read_bytes()
        (self.machine, self.nscns, self.timdat, self.symptr,
         self.nsyms, self.opthdr, self.flags) = struct.unpack(COFF_HDR, self.data[:20])
        sht = 20 + self.opthdr
        self.sections = []
        for i in range(self.nscns):
            b = self.data[sht + i * 40:sht + i * 40 + 40]
            (name, paddr, vaddr, size, scnptr, relptr,
             _linep, nrel, _nline, fl) = struct.unpack(SECT_HDR, b)
            self.sections.append(dict(
                idx=i + 1,
                name=name.rstrip(b"\x00").decode("latin-1"),
                paddr=paddr, vaddr=vaddr, size=size, scnptr=scnptr,
                relptr=relptr, nrel=nrel, flags=fl,
                data=self.data[scnptr:scnptr + size] if scnptr else b"",
            ))
        self.symbols = self._parse_symbols()
        self.relocs = self._parse_relocs()

    def _parse_symbols(self):
        syms = []
        strtab_off = self.symptr + self.nsyms * 18
        i = 0
        while i < self.nsyms:
            o = self.symptr + i * 18
            nm, value, secnum, typ, cls, naux = struct.unpack(SYM, self.data[o:o + 18])
            if nm[:4] == b"\x00\x00\x00\x00":
                stroff = struct.unpack("<I", nm[4:])[0]
                if stroff:
                    name = self.data[strtab_off + stroff:].split(b"\x00", 1)[0].decode("latin-1")
                else:
                    name = ""
            else:
                name = nm.rstrip(b"\x00").decode("latin-1")
            syms.append(dict(index=i, name=name, value=value, secnum=secnum,
                             type=typ, cls=cls, naux=naux))
            i += 1 + naux
        return syms

    def _parse_relocs(self):
        table = {}
        for s in self.sections:
            recs = []
            for k in range(s["nrel"]):
                o = s["relptr"] + k * RELO_SIZE
                vaddr, symndx, typ = struct.unpack(RELO, self.data[o:o + RELO_SIZE])
                recs.append(dict(vaddr=vaddr - s["vaddr"], symndx=symndx, type=typ))
            table[s["idx"]] = recs
        return table


def emit_obj(text: bytes, relocs: list, symbols: list) -> bytes:
    sections = [(b".text", text), (b".data", b""), (b".bss", b"")]
    symtab = []
    for i, (nm, _d) in enumerate(sections):
        symtab.append(dict(name=nm.decode(), value=0, secnum=i + 1, cls=C_STAT, type=3, naux=1))
    for name, value, secnum, cls in symbols:
        symtab.append(dict(name=name, value=value, secnum=secnum, cls=cls, type=0, naux=0))
    known = {s["name"] for s in symtab}
    for _off, symname, _typ in relocs:
        if symname not in known:
            symtab.append(dict(name=symname, value=0, secnum=0, cls=C_EXT, type=0, naux=0))
            known.add(symname)

    nxt = 0
    for s in symtab:
        s["index"] = nxt
        nxt += 1 + s["naux"]

    cur = 20 + 40 * len(sections)
    sec_vaddr, scnptr, relptr = [], [], []
    voff = 0
    for i, (_nm, content) in enumerate(sections):
        sec_vaddr.append(voff)
        voff += len(content)
        scnptr.append(cur)
        cur += len(content)
    for i in range(len(sections)):
        relptr.append(cur if (i == 0 and relocs) else 0)
        if i == 0 and relocs:
            cur += len(relocs) * RELO_SIZE

    symptr = cur
    nsyms = sum(1 + s["naux"] for s in symtab)
    strtab = bytearray(4)
    sym_bytes = bytearray()
    for s in symtab:
        n = s["name"].encode()
        if len(n) <= 8:
            nm = n.ljust(8, b"\x00")
        else:
            nm = b"\x00\x00\x00\x00" + struct.pack("<I", len(strtab))
            strtab += n + b"\x00"
        sym_bytes += struct.pack(SYM, nm, s["value"], s["secnum"], s["type"], s["cls"], s["naux"])
        sym_bytes += b"\x00" * (18 * s["naux"])

    out = bytearray()
    out += struct.pack(COFF_HDR, 0x014C, len(sections), 0, symptr, nsyms, 0, ABSFLAGS)
    for i, (nm, content) in enumerate(sections):
        out += struct.pack(
            SECT_HDR, nm[:8], sec_vaddr[i], sec_vaddr[i],
            len(content), scnptr[i] if content else 0,
            relptr[i], 0, len(relocs) if i == 0 else 0, 0, ABSFLAGS,
        )
    for _nm, content in sections:
        out += content
    name_to_idx = {s["name"]: s["index"] for s in symtab}
    for off, symname, typ in relocs:
        out += struct.pack(RELO, off + sec_vaddr[0], name_to_idx[symname], typ)
    out += sym_bytes
    struct.pack_into("<I", strtab, 0, len(strtab))
    out += bytes(strtab)
    return bytes(out)


def split_obj(obj_path: Path, outdir: Path, prefix: str) -> None:
    o = CoffObj(obj_path)
    outdir.mkdir(parents=True, exist_ok=True)
    text = o.sections[0]["data"]
    size = o.sections[0]["size"]

    fns = []
    for s in o.symbols:
        if s["secnum"] != 1 or not s["name"]:
            continue
        if s["name"] in (".text", "gcc2_compiled.", "___gnu_compiled_c", "___gnu_compiled_cplusplus"):
            continue
        if s["cls"] == C_LABEL:
            continue
        if s["value"] != 0:
            fns.append((s["name"], s["value"]))
    fns = sorted(set(fns), key=lambda t: (t[1], 0 if t[0].startswith("_pad_") else 1, t[0]))

    spans = []
    for i, (nm, start) in enumerate(fns):
        end = fns[i + 1][1] if i + 1 < len(fns) else size
        if start == end and nm.startswith("_pad_"):
            continue
        spans.append(("slice:" + nm, start, end))

    covered, pool = 0, []
    for _n, s, e in spans:
        if s > covered:
            pool.append((covered, s))
        covered = max(covered, e)
    if covered < size:
        pool.append((covered, size))

    sym_by_index = {s["index"]: s for s in o.symbols}
    rels = o.relocs.get(1, [])
    pool_name = prefix + "POOL"

    def target_of(rec):
        s = sym_by_index[rec["symndx"]]
        addend = struct.unpack("<I", text[rec["vaddr"]:rec["vaddr"] + 4])[0]
        if s["secnum"] == 1:
            return (s["value"] + addend) & 0xFFFFFFFF
        return None

    def covering(target):
        for nm, s, e in spans:
            if s <= target < e:
                return nm, s
        return None, None

    def pool_local(target):
        base = 0
        for s, e in pool:
            if s <= target < e:
                return base + (target - s)
            base += e - s
        return target - (pool[0][0] if pool else 0)

    allspans = list(spans)
    if pool:
        allspans.append((pool_name, pool[0][0], size))
        allspans.sort(key=lambda t: t[1])

    for nm, start, end in allspans:
        if nm == pool_name:
            content = bytearray(b"".join(text[s:e] for s, e in pool))
            loc_map = {}
            acc = 0
            for s, e in pool:
                for off in range(s, e):
                    loc_map[off] = acc + (off - s)
                acc += e - s
            is_member = lambda off: off in loc_map
            to_local = lambda off: loc_map[off]
            syms = [(pool_name, 0, 1, C_EXT)]
        else:
            content = bytearray(text[start:end])
            is_member = lambda off, s=start, e=end: s <= off < e
            to_local = lambda off, s=start: off - s
            syms = [(nm.split(":", 1)[1], 0, 1, C_EXT)]

        out_rel = []
        for rec in rels:
            off = rec["vaddr"]
            if not is_member(off):
                continue
            pos = to_local(off)
            tgt = target_of(rec)
            if tgt is None:
                s = sym_by_index[rec["symndx"]]
                if rec["type"] == R_PCRLONG:
                    a = struct.unpack("<i", content[pos:pos + 4])[0]
                    content[pos:pos + 4] = struct.pack("<I", (a + start) & 0xFFFFFFFF)
                out_rel.append((pos, s["name"], rec["type"]))
            else:
                owner, ostart = covering(tgt)
                if owner is None:
                    ownname, addend = pool_name, pool_local(tgt)
                else:
                    ownname, addend = owner.split(":", 1)[1], tgt - ostart
                out_rel.append((pos, ownname, rec["type"]))
                content[pos:pos + 4] = struct.pack("<I", addend)

        (outdir / f"{prefix}_{start:04X}.O").write_bytes(emit_obj(bytes(content), out_rel, syms))


def trim_obj(obj_path: Path, keep: int, drop_tail_relocs: bool = False) -> None:
    o = CoffObj(obj_path)
    size = o.sections[0]["size"]
    if not (1 <= keep <= size):
        raise SystemExit(f"trim {obj_path.name}: {keep} outside 1..{size}")
    blob = bytearray(obj_path.read_bytes())
    opthdr = struct.unpack("<H", blob[16:18])[0]
    struct.pack_into("<I", blob, 20 + opthdr + 16, keep)
    if drop_tail_relocs and any(r["vaddr"] >= keep for r in o.relocs.get(1, [])):
        relptr = o.sections[0]["relptr"]
        kept_raw = b"".join(
            bytes(blob[relptr + i * 10:relptr + (i + 1) * 10])
            for i, r in enumerate(o.relocs.get(1, []))
            if r["vaddr"] < keep
        )
        blob[relptr:relptr + len(kept_raw)] = kept_raw
        struct.pack_into("<H", blob, 20 + opthdr + 32, len(kept_raw) // 10)
    obj_path.write_bytes(bytes(blob))


def alignfix(asm_path: Path) -> None:
    pat = re.compile(r"^(?P<lead>\s*)\.align(?P<rest>\s+[0-9]+(?:\s*,\s*[^#\n]*)?)\s*$")
    out = []
    for line in asm_path.read_text().splitlines(keepends=True):
        body = line.rstrip("\r\n")
        m = pat.match(body)
        if m:
            out.append(f"{m.group('lead')}.balign{m.group('rest')}" + line[len(body):])
        else:
            out.append(line)
    asm_path.write_text("".join(out))


def read_ar(path: Path) -> dict[str, bytes]:
    data = path.read_bytes()
    if data[:8] != b"!<arch>\n":
        raise SystemExit(f"{path}: not an ar archive")
    off = 8
    out = {}
    while off + 60 <= len(data):
        hdr = data[off:off + 60]
        name = hdr[:16].decode("latin1").strip().rstrip("/")
        sz = int(hdr[48:58].decode("latin1").strip())
        body = data[off + 60:off + 60 + sz]
        if name not in ("", "/", "//"):
            out[name] = body
        off += 60 + sz + (sz & 1)
    return out


def prep_djgpp(tc_lib: Path, out_ar_dir: Path, out_slices_dir: Path, tsv_path: Path) -> None:
    out_ar_dir.mkdir(parents=True, exist_ok=True)
    out_slices_dir.mkdir(parents=True, exist_ok=True)
    raw = (tc_lib / "libc.a").read_bytes()
    if raw.count(OLD_STAMP) != 2:
        raise SystemExit(f"Expected DJGPP 2.01 libc.a timestamp in {tc_lib / 'libc.a'}")
    p5_libc = out_ar_dir / "LIBC.A"
    p5_libc.write_bytes(raw.replace(OLD_STAMP, NEW_STAMP))
    archives = {
        "libc.a": read_ar(tc_lib / "libc.a"),
        "libgcc.a": read_ar(tc_lib / "libgcc.a"),
        "p5_LIBC.A": read_ar(p5_libc),
    }
    for ln in tsv_path.read_text().splitlines():
        if not ln.strip() or ln.startswith("#"):
            continue
        slice_name, ar_name, mem_name = ln.split("\t")[:3]
        (out_slices_dir / slice_name).write_bytes(archives[ar_name][mem_name])


def place_layout(builddir: Path, layout_path: Path, base_objs: list[str], text_start: int = 0x10A8) -> str:
    rows = []
    for ln in layout_path.read_text().splitlines():
        ln = ln.split("#", 1)[0].strip()
        if not ln:
            continue
        va_s, obj = ln.split("\t")[:2]
        rows.append((int(va_s, 0), obj.strip()))
    rows.sort()

    align4 = lambda x: (x + 3) & ~3
    order = list(base_objs)
    cursor = text_start
    for b in base_objs:
        cursor = align4(cursor) + CoffObj(builddir / b).sections[0]["size"]
    for i, (vaddr, obj) in enumerate(rows):
        p = builddir / obj
        if not p.is_file():
            raise SystemExit(f"place: missing {obj} in {builddir}")
        size = CoffObj(p).sections[0]["size"]
        nxt = rows[i + 1][0] if i + 1 < len(rows) else None
        if nxt is not None and (nxt - vaddr) < size:
            raise SystemExit(f"place: {obj} ({size} B) exceeds slot to {nxt:#x} ({nxt - vaddr} B)")
        start = align4(cursor)
        gap = vaddr - start
        if gap < 0:
            raise SystemExit(f"place: {obj} at {vaddr:#x} overlaps by {-gap} B")
        if gap:
            fn = f"P_{start:05X}.O"
            (builddir / fn).write_bytes(emit_obj(bytes([FILL_BYTE]) * gap, [], []))
            order.append(fn)
        order.append(obj)
        cursor = vaddr + size
    return " ".join(order)


def main() -> int:
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest="cmd", required=True)

    p_sp = sub.add_parser("split")
    p_sp.add_argument("obj", type=Path)
    p_sp.add_argument("--outdir", type=Path, required=True)
    p_sp.add_argument("--prefix", required=True)

    p_tr = sub.add_parser("trim")
    p_tr.add_argument("builddir", type=Path)
    p_tr.add_argument("trims_tsv", type=Path)

    p_af = sub.add_parser("alignfix")
    p_af.add_argument("asm", type=Path)

    p_dj = sub.add_parser("prep-djgpp")
    p_dj.add_argument("--tc-lib", type=Path, required=True)
    p_dj.add_argument("--ar-dir", type=Path, required=True)
    p_dj.add_argument("--slices-dir", type=Path, required=True)
    p_dj.add_argument("--tsv", type=Path, required=True)

    p_pl = sub.add_parser("place")
    p_pl.add_argument("--builddir", type=Path, required=True)
    p_pl.add_argument("--layout", type=Path, required=True)
    p_pl.add_argument("--base", required=True)

    a = ap.parse_args()
    if a.cmd == "split":
        split_obj(a.obj, a.outdir, a.prefix)
    elif a.cmd == "trim":
        for ln in a.trims_tsv.read_text().splitlines():
            if not ln.strip() or ln.startswith("#"):
                continue
            obj, sz_s, mode = ln.split("\t")[:3]
            trim_obj(a.builddir / obj, int(sz_s), drop_tail_relocs=mode.startswith("mix="))
    elif a.cmd == "alignfix":
        alignfix(a.asm)
    elif a.cmd == "prep-djgpp":
        prep_djgpp(a.tc_lib, a.ar_dir, a.slices_dir, a.tsv)
    elif a.cmd == "place":
        print(place_layout(a.builddir, a.layout, a.base.split()))
    return 0


if __name__ == "__main__":
    sys.exit(main())
