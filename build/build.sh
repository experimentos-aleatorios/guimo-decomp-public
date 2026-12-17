#!/usr/bin/env bash
# End-to-end byte-matching build for Guimo (DJGPP 2.01 / GCC 2.7.2.1).
# Produces build/out/GUIMO.EXE (549,888 B, expected SHA-256 9c0e5b96d9d36c89ef2da5f444502ff232399987052f428ce172c98bef40889a).
set -eu

REPO="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
TC="${TC:-$REPO/toolchain}"
NATIVE_CC="${NATIVE_CC:-$TC/native/build-2721}"
NATIVE_GAS="${NATIVE_GAS:-$TC/native/gas-2.7-i386coff/as}"
NATIVE_AS="${NATIVE_AS:-1}"
OUT="${OUT:-$REPO/build/out}"
STAGE="$OUT/stage"
ARDIR="$OUT/ar"
SLICE_CACHE="$OUT/slices"
EXPECTED_SHA="9c0e5b96d9d36c89ef2da5f444502ff232399987052f428ce172c98bef40889a"

[ -f "$TC/djgpp/lib/libc.a" ] || { echo "error: missing $TC/djgpp/lib/libc.a (run 'make toolchain' or set TC=...)" >&2; exit 2; }
[ -x "$NATIVE_CC/xgcc" ] && [ -x "$NATIVE_CC/cc1" ] && [ -x "$NATIVE_CC/cc1plus" ] || {
  echo "error: missing native GCC 2.7.2.1 (xgcc/cc1/cc1plus) in $NATIVE_CC (run 'make native-cc' or set NATIVE_CC=...)" >&2
  exit 2
}

# Prepare LF-normalized DJGPP header mirror for host GCC 2.7.2.1
NATIVE_INC="${NATIVE_INC:-$TC/native/include-lf}"
if [ ! -d "$NATIVE_INC" ]; then
  echo "[build] creating LF mirror of DJGPP headers in $NATIVE_INC"
  mkdir -p "$NATIVE_INC"
  ( cd "$TC/djgpp/include" && find . -type f | while read -r f; do
      mkdir -p "$NATIVE_INC/$(dirname "$f")"
      tr -d '\r' < "$f" > "$NATIVE_INC/$f"
    done )
fi

rm -rf "$STAGE"
mkdir -p "$STAGE" "$ARDIR" "$SLICE_CACHE"
cd "$STAGE"

# 1. Prepare timestamp-normalized DJGPP libc.a and extract the 161 verbatim DJGPP library slices
echo "[build] preparing DJGPP 2.01 library slices..."
python3 "$REPO/build/coff_prep.py" prep-djgpp \
  --tc-lib "$TC/djgpp/lib" \
  --ar-dir "$ARDIR" \
  --slices-dir "$SLICE_CACHE" \
  --tsv "$REPO/build/djgpp_slices.tsv"

B1_FLAGS="-fomit-frame-pointer -m486 -malign-functions=4 -malign-loops=2 -malign-jumps=4"
USE_HOST_GAS=0
if [ "$NATIVE_AS" = "1" ] && [ -x "$NATIVE_GAS" ]; then
  USE_HOST_GAS=1
  echo "[build] assembling with native GNU as 2.7 ($NATIVE_GAS)"
else
  echo "[build] assembling in DOSBox-X with DJGPP as.exe"
fi

# Helper: compile one C/C++ TU with native GCC 2.7.2.1
compile_tu() {
  local src="$1" stem="$2" opt="$3" flg="$4"
  local flags=""
  [ -n "$opt" ] && flags="$flags $(tr -d '\r' < "$REPO/$opt" | tr '\n' ' ')"
  flags="$flags $B1_FLAGS"
  [ -n "$flg" ] && flags="$flags $(tr -d '\r' < "$REPO/$flg" | tr '\n' ' ')"
  local lang="-x c"
  if grep -q 'extern "C"' "$REPO/$src" 2>/dev/null; then
    lang="-x c++"
  fi
  # shellcheck disable=SC2086
  "$NATIVE_CC/xgcc" -B"$NATIVE_CC/" -I"$REPO/include" -I"$STAGE" -I"$NATIVE_INC" \
    $flags $lang -S "$REPO/$src" -o "$STAGE/$stem.S" 2> "$STAGE/$stem.NLOG"
}

# 2. Build the 4 cached source TUs (F2, G2, G2R, TF) into $SLICE_CACHE
echo "[build] compiling base source TUs (F2, G2, G2R, TF)..."
compile_cached() {
  local src="$1" opt="$2" extra="$3" prefix="$4"
  local flags
  flags="$(tr -d '\r' < "$REPO/$opt" | tr '\n' ' ') $B1_FLAGS $extra"
  # shellcheck disable=SC2086
  "$NATIVE_CC/xgcc" -B"$NATIVE_CC/" -I"$REPO/include" -I"$NATIVE_INC" \
    $flags -x c -S "$REPO/$src" -o "$STAGE/_C_${prefix}.S"
  if [ "$USE_HOST_GAS" = "1" ]; then
    "$NATIVE_GAS" "$STAGE/_C_${prefix}.S" -o "$STAGE/_C_${prefix}.O"
  fi
}
compile_cached src/fio2/fio2.c    src/fio2/gcc.opt ""                        F2
compile_cached src/g2/g2.c        src/g2/gcc.opt   "-fno-omit-frame-pointer" G2
compile_cached src/g2r/g2r.c      src/g2r/gcc.opt  "-fno-omit-frame-pointer" G2R
compile_cached src/tier/tier_fp.c src/tier/gcc.opt "-fno-omit-frame-pointer" TF

# 3. Compile crt0, core TUs, and all 502 TUs from build/tus.tsv
echo "[build] compiling crt0 + core TUs + 502 game TUs..."
tr -d '\r' < "$REPO/src/crt0/crt0.s" > "$STAGE/CRT0.S"
tr -d '\r' < "$REPO/src/crt0/sbrk16.ah" > "$STAGE/sbrk16.ah"
tr -d '\r' < "$REPO/src/crt0/exit16.ah" > "$STAGE/exit16.ah"
CRT_FLAGS="$(tr -d '\r' < "$REPO/src/crt0/gcc.opt" | tr '\n' ' ')"
# shellcheck disable=SC2086
"$NATIVE_CC/xgcc" -B"$NATIVE_CC/" $CRT_FLAGS -I"$STAGE" -I- -I"$NATIVE_INC" -E "$STAGE/CRT0.S" -o "$STAGE/CRT0ST.S"

ASLIST="$STAGE/AS.LIST"
: > "$ASLIST"

emit_as() {
  local stem="$1" extra="${2:-}"
  if [ "$USE_HOST_GAS" = "1" ]; then
    # shellcheck disable=SC2086
    "$NATIVE_GAS" $extra "$STAGE/$stem.S" -o "$STAGE/$stem.O"
  else
    printf 'as %s%s.S -o %s.O\n' "$extra" "$stem" "$stem" >> "$ASLIST"
  fi
}

emit_as CRT0ST
compile_tu src/npxsetup/npxsetup.c NPXSET src/npxsetup/gcc.opt ""
emit_as NPXSET "-L "
compile_tu src/fio/fio.c           FIO    src/fio/gcc.opt ""
emit_as FIO
compile_tu src/main/main.c         MAIN   src/fio/gcc.opt ""
emit_as MAIN
compile_tu src/bss/stage_bss.c     BSS    "" ""
emit_as BSS

while IFS=$'\t' read -r src nm opt flg; do
  [ -z "$src" ] && continue
  case "$src" in \#*) continue ;; esac
  compile_tu "$src" "$nm" "$opt" "$flg"
  if [ "$nm" = "G_02" ]; then
    python3 "$REPO/build/coff_prep.py" alignfix "$STAGE/$nm.S"
  fi
  emit_as "$nm"
done < "$REPO/build/tus.tsv"

# Assemble inside DOSBox-X if host gas is disabled/unavailable
if [ "$USE_HOST_GAS" = "0" ]; then
  for pre in F2 G2 G2R TF; do
    printf 'as _C_%s.S -o _C_%s.O\n' "$pre" "$pre" >> "$ASLIST"
  done
  sed 's/$/\r/' "$ASLIST" > "$STAGE/ASRUN.BAT"
  python3 "$REPO/build/dos_run.py" \
    --work "$STAGE" --mount D "$TC" \
    --set 'DJGPP=D:\DJGPP\DJGPP.ENV' --set 'PATH=D:\DJGPP\BIN' \
    --cmd 'C:' --cmd 'cwsdpmi -p' \
    --cmd 'redir -o AS.LOG -eo -x -t ASRUN.BAT' \
    --timeout 1800
fi

# Split the 4 cached source TUs into $SLICE_CACHE
for pre in F2 G2 G2R TF; do
  python3 "$REPO/build/coff_prep.py" split "$STAGE/_C_${pre}.O" --outdir "$SLICE_CACHE" --prefix "$pre"
done
cp -f "$SLICE_CACHE/F2_02E0.O" "$SLICE_CACHE/F2_02F0.O"
cp -f "$SLICE_CACHE/F2_03C0.O" "$SLICE_CACHE/F2_03D0.O"
cp -f "$SLICE_CACHE/F2_04F0.O" "$SLICE_CACHE/F2_0500.O"

# 4. Split multi-function objects listed in build/splits.tsv
echo "[build] splitting objects and applying alignment trims..."
while IFS=$'\t' read -r obj pre; do
  [ -z "$obj" ] && continue
  case "$obj" in \#*) continue ;; esac
  python3 "$REPO/build/coff_prep.py" split "$STAGE/$obj" --outdir "$STAGE" --prefix "$pre"
done < "$REPO/build/splits.tsv"

# Overlay cached DJGPP library & base slices where not freshly built
for f in "$SLICE_CACHE"/*.O; do
  bn="$(basename "$f")"
  [ -f "$STAGE/$bn" ] || cp "$f" "$STAGE/$bn"
done

# Apply exact alignment trims from build/trims.tsv
python3 "$REPO/build/coff_prep.py" trim "$STAGE" "$REPO/build/trims.tsv"

# 5. Place objects at layout addresses and assemble LINK.RSP
echo "[build] placing 1,083 layout rows and linking via DJGPP ld + stubify..."
LINKOBJS="$(python3 "$REPO/build/coff_prep.py" place \
  --builddir "$STAGE" \
  --layout "$REPO/build/layout.tsv" \
  --base "CRT0ST.O GDATA.O GDATA2.O FIO.O BSS.O")"

# Preserve exact COMMON allocation order (infostrc.o after LC_005.O; errno.o and COMMONS.O at tail)
ar p "$ARDIR/LIBC.A" infostrc.o > "$STAGE/infostrc.o"
ar p "$ARDIR/LIBC.A" errno.o    > "$STAGE/errno.o"
LINKOBJS="$(printf '%s' "$LINKOBJS" | sed 's/\bLC_005\.O\b/LC_005.O infostrc.o/')"
printf '%s errno.o COMMONS.O\r\n' "$LINKOBJS" > "$STAGE/LINK.RSP"

# 6. Link and stubify in DOSBox-X using DJGPP 2.01 ld + src/link/djgpp.djl
python3 "$REPO/build/dos_run.py" \
  --work "$STAGE" --mount D "$TC" --mount E "$ARDIR" --mount F "$REPO/src/link" \
  --set 'DJGPP=D:\DJGPP\DJGPP.ENV' --set 'PATH=D:\DJGPP\BIN' \
  --cmd 'C:' --cmd 'cwsdpmi -p' \
  --cmd 'redir -o LINK.LOG -eo -x -t gcc -s -nostartfiles -LE:/ -LF:/ -Wl,-Map=MAP.TXT -o GUIMO.EXE @LINK.RSP -lgcc' \
  --timeout 300

[ -f "$STAGE/GUIMO.EXE" ] || {
  echo "error: link failed (LINK.LOG follows):" >&2
  cat "$STAGE/LINK.LOG" >&2 || true
  exit 1
}

cp "$STAGE/GUIMO.EXE" "$OUT/GUIMO.EXE"
GOT_SHA="$(sha256sum "$OUT/GUIMO.EXE" | awk '{print $1}')"
GOT_SZ="$(stat -c%s "$OUT/GUIMO.EXE")"
echo "[build] built $OUT/GUIMO.EXE ($GOT_SZ B, sha256 $GOT_SHA)"

if [ "$GOT_SHA" = "$EXPECTED_SHA" ]; then
  echo "[build] MATCH: byte-identical to original guimo.exe ($GOT_SZ / 549888 B)"
else
  echo "[build] MISMATCH: expected $EXPECTED_SHA, got $GOT_SHA" >&2
  exit 1
fi

if [ -n "${VERIFY:-}" ] && [ -f "$VERIFY" ]; then
  cmp -s "$VERIFY" "$OUT/GUIMO.EXE" && echo "[build] cmp PASS against $VERIFY" || {
    echo "[build] cmp FAIL against $VERIFY" >&2
    exit 1
  }
fi
