#!/usr/bin/env bash
# Fetch and extract the upstream DJGPP 2.01 / GCC 2.7.2.1 / binutils 2.7 toolchain.
set -eu

REPO="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
TC="${TC:-$REPO/toolchain}"
DL="$TC/dl"
mkdir -p "$DL" "$TC/djgpp"

command -v curl >/dev/null || { echo "error: curl is required" >&2; exit 2; }
command -v unzip >/dev/null || { echo "error: unzip is required" >&2; exit 2; }

fetch() {
  local name="$1"; shift
  if [ -s "$DL/$name" ]; then
    echo "[fetch] have $name"
    return 0
  fi
  for url in "$@"; do
    echo "[fetch] $name <- $url"
    if curl -fsSL --max-time 600 -o "$DL/$name.part" "$url"; then
      mv "$DL/$name.part" "$DL/$name"
      return 0
    fi
  done
  echo "error: could not fetch $name" >&2
  return 1
}

D="https://www.delorie.com/pub/djgpp"
A="https://archive.org/download/mbnet1996"
L="https://www.ludd.ltu.se/~ams/djgpp/old"
G="https://ftp.gnu.org/old-gnu/binutils"

fetch djdev201.zip      "$D/deleted/v2/djdev201.zip"      "$A/djdev201.zip"
fetch gcc2721b.zip      "$L/v2gnu/gcc2721b.zip"           "$A/gcc2721b.zip"
fetch bnu27b.zip        "$D/deleted/v2gnu/bnu27b.zip"     "$A/bnu27b.zip"
fetch csdpmi3b.zip      "$D/deleted/v2misc/csdpmi3b.zip"  "$A/csdpmi3b.zip"
fetch gcc2721s.zip      "$L/v2gnu/gcc2721s.zip"           "$A/gcc2721s.zip" || true
fetch binutils-2.7.tar.gz "$G/binutils-2.7.tar.gz"        || true

echo "[fetch] extracting DJGPP 2.01 packages into $TC/djgpp"
( cd "$TC/djgpp" && unzip -qq -o "$DL/djdev201.zip" && unzip -qq -o "$DL/gcc2721b.zip" && unzip -qq -o "$DL/bnu27b.zip" )

if [ ! -s "$TC/djgpp/bin/CWSDPMI.EXE" ]; then
  tmp="$(mktemp -d)"
  ( cd "$tmp" && unzip -qq -o "$DL/csdpmi3b.zip" )
  cp "$tmp/BIN/CWSDPMI.EXE" "$TC/djgpp/bin/CWSDPMI.EXE" 2>/dev/null || cp "$tmp/bin/cwsdpmi.exe" "$TC/djgpp/bin/CWSDPMI.EXE"
  rm -rf "$tmp"
fi

echo "[fetch] DJGPP 2.01 ready at $TC/djgpp"
echo "[fetch] Next: run 'bash build/build_native_cc.sh' to build native Linux gcc 2.7.2.1 (cc1/cc1plus) and gas 2.7."
