#!/usr/bin/env bash
# Build native Linux 32-bit GCC 2.7.2.1 (cc1, cc1plus, cccp, xgcc) and GNU as 2.7
# targeting i386-coff (DJGPP 2.01) from upstream gcc2721s.zip and binutils-2.7.tar.gz.
# Requires: 32-bit host C compiler (gcc-multilib on x86_64 Linux), python3, make, unzip, tar.
set -eu

REPO="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
TC="${TC:-$REPO/toolchain}"
DL="$TC/dl"
OUT_CC="$TC/native/build-2721"
OUT_GAS="$TC/native/gas-2.7-i386coff"

# ---- 1. Native GCC 2.7.2.1 (cc1 + cc1plus + cccp + xgcc) ----
if [ ! -x "$OUT_CC/cc1" ] || [ ! -x "$OUT_CC/cc1plus" ]; then
  [ -f "$DL/gcc2721s.zip" ] || { echo "error: missing $DL/gcc2721s.zip (run build/fetch_toolchain.sh)" >&2; exit 1; }
  echo "[native-cc] building GCC 2.7.2.1 (cc1, cc1plus, cccp, xgcc)..."
  mkdir -p "$OUT_CC"
  ( cd "$OUT_CC" && unzip -qq -o "$DL/gcc2721s.zip" )
  # Move extracted subdirectory up if nested
  if [ ! -f "$OUT_CC/makefile" ] && [ -f "$OUT_CC/gnu/gcc-2721/makefile" ]; then
    mv "$OUT_CC"/gnu/gcc-2721/* "$OUT_CC/"
  fi
  cd "$OUT_CC"

  # Restore long filenames from DOS 8.3 names expected by makefile
  python3 - <<'PY'
import os, re
text = open("makefile", errors="replace").read()
names = set(re.findall(r"\b[A-Za-z][A-Za-z0-9_.\-]*\.[A-Za-z0-9]{1,5}\b", text))
names.add("move-if-change")
for name in sorted(names):
    if os.path.exists(name) or os.path.islink(name):
        continue
    if "." in name:
        stem, ext = name.rsplit(".", 1)
        short = stem[:8] + "." + ext[:3]
    else:
        short = name[:8]
    if short != name and os.path.exists(short):
        os.symlink(short, name)
for sub in ("cp", "ada"):
    for long_n, short_n in (("lang-specs.h", "lang-spe.h"), ("lang-options.h", "lang-opt.h")):
        p_s = os.path.join(sub, short_n)
        p_l = os.path.join(sub, long_n)
        if os.path.exists(p_s) and not os.path.exists(p_l):
            os.symlink(short_n, p_l)
PY

  # Minimal Linux host config (target stays config/i386/go32.h)
  for h in config.h hconfig.h tconfig.h; do
    cat > "$h" <<'EOF'
#include "i386/xm-i386.h"
#define HAVE_PUTENV 1
#define HAVE_STRERROR 1
#define HAVE_VPRINTF 1
#define HAVE_UNISTD_H 1
EOF
  done
  tr -d '\r' < config/i386/i386.md > config/i386/i386.md.lf && mv config/i386/i386.md.lf config/i386/i386.md
  ln -sf config/i386/i386.md md
  cp -f move-if- update 2>/dev/null || cp -f move-if-change update
  chmod +x update
  sed -i 's/errno < sys_nerr/1/g' gcc.c
  python3 - <<'PY'
s = open("obstack.h").read()
s = s.replace("*((void **)__o->next_free)++ = ((void *)datum);",
              "(*((void **)__o->next_free) = ((void *)datum), __o->next_free += sizeof(void *));")
s = s.replace("*((int *)__o->next_free)++ = ((int)datum);",
              "(*((int *)__o->next_free) = ((int)datum), __o->next_free += sizeof(int));")
s = s.replace("(*((void **)(h)->next_free)++ = (void *)aptr)",
              "(*((void **)(h)->next_free) = (void *)(aptr), (h)->next_free += sizeof(void *))")
s = s.replace("(*((int *)(h)->next_free)++ = (int)aint)",
              "(*((int *)(h)->next_free) = (int)(aint), (h)->next_free += sizeof(int))")
open("obstack.h", "w").write(s)
PY

  PATH=".:$PATH" make -f makefile CC="gcc -m32 -std=gnu89 -fcommon -fno-strict-aliasing -w" \
    CFLAGS="-O1 -w" LANGUAGES="c" xgcc cccp cc1

  # Build cc1plus linked against the same backend objects
  if [ -d "$OUT_CC/cp" ] && [ -f "$OUT_CC/s-objlis" ]; then
    TMP="$(mktemp -d)"
    cp -a "$OUT_CC/cp/." "$TMP/"
    cp -a "$OUT_CC/obstack.h" "$TMP/"
    cd "$TMP"
    grep -q 'YYEMPTY' parse.h 2>/dev/null || grep '^#define[[:space:]]*YYEMPTY' parse.c >> parse.h || true
    CC_CMD="gcc -m32 -std=gnu89 -fcommon -fno-strict-aliasing -O1 -w -DIN_GCC -I. -I$OUT_CC -I$OUT_CC/config"
    CXX_SRCS="call.c decl.c errfn.c expr.c pt.c sig.c typeck2.c class.c decl2.c error.c gc.c lex.c parse.c ptree.c spew.c typeck.c cvt.c edsel.c except.c init.c method.c search.c tree.c xref.c repo.c"
    for s in $CXX_SRCS; do $CC_CMD -c "$s" -o "${s%.c}.o"; done
    BACKEND_OBJS="$(tr -d '\r' < "$OUT_CC/s-objlis" | sed "s|\.\./|$OUT_CC/|g")"
    CXX_OBJS="$(for s in $CXX_SRCS; do printf '%s ' "${s%.c}.o"; done)"
    gcc -m32 -std=gnu89 -fcommon -fno-strict-aliasing -O1 -w -o "$OUT_CC/cc1plus" \
      $CXX_OBJS $BACKEND_OBJS "$OUT_CC/c-common.o" "$OUT_CC/c-pragma.o" "$OUT_CC/obstack.o"
    chmod +x "$OUT_CC/cc1plus"
    rm -rf "$TMP"
  fi
fi

# ---- 2. Native GNU as 2.7 (i386-coff with DJGPP power-of-two .align) ----
if [ ! -x "$OUT_GAS/as" ] && [ -f "$DL/binutils-2.7.tar.gz" ]; then
  echo "[native-gas] building GNU as 2.7 (i386-coff)..."
  TMP="$(mktemp -d)"
  tar xzf "$DL/binutils-2.7.tar.gz" -C "$TMP"
  cd "$TMP/binutils-2.7"
  printf '#!/bin/sh\necho "$1"\n' > config.sub
  printf '#!/bin/sh\necho i686-pc-linux-gnu\n' > config.guess
  chmod +x config.sub config.guess
  sed -i 's/^static int flag_16bit_code;/int flag_16bit_code;/' gas/config/tc-i386.c
  python3 - <<'PY'
p = 'gas/config/tc-i386.h'
open(p, 'w').write(open(p).read().replace('extern const struct relax_type md_relax_table[];\n', ''))
p = 'gas/tc.h'
open(p, 'w').write(open(p).read().replace(
    'typedef struct relax_type relax_typeS;',
    'typedef struct relax_type relax_typeS;\n\nextern const relax_typeS md_relax_table[];'
))
p = 'gas/config/tc-i386.c'
old = ('#ifndef OBJ_AOUT\n  {"align", s_align_bytes, 0},\n#else\n  {"align", s_align_ptwo, 0},\n#endif')
open(p, 'w').write(open(p).read().replace(old, '  {"align", s_align_ptwo, 0},'))
PY
  mkdir build && cd build
  CC="gcc -m32 -std=gnu89 -fcommon" CFLAGS="-O2 -w" \
    ../configure --host=i686-pc-linux-gnu --target=i386-unknown-coff --disable-nls --disable-werror >/dev/null 2>&1
  make -j2 CC="gcc -m32 -std=gnu89 -fcommon" CFLAGS="-O2 -w" all-gas >/dev/null 2>&1
  mkdir -p "$OUT_GAS"
  cp gas/as.new "$OUT_GAS/as"
  chmod +x "$OUT_GAS/as"
  rm -rf "$TMP"
fi

echo "[native] ready: $OUT_CC (cc1, cc1plus) and $OUT_GAS (as)"
