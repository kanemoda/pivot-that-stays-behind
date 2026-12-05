#!/bin/bash
# fetch_third_party.sh: download the third-party sources that this repository does not redistribute, check
# their SHA-256, and generate from them the copies that some programs include.
#
# usage: code/fetch_third_party.sh          (from any directory; needs curl, patch and python3)
#        PY=/path/to/python3 code/fetch_third_party.sh
#
# Every file is fetched at a fixed revision: the GCC release tags, and for the moving branches the commit
# whose version of the file was read for the paper (3-4 December 2026). Downloads go to third_party/ at the
# repository root. Generated files:
#   code/sim/realsort_copies.h            make_realsort.py from the seven GCC releases
#                                         (included by realsort.cpp and realsort_v2.cpp)
#   code/patch/sort_patch_copies.h        make_sort_patch_copies.py from GCC master, before and after
#                                         patch/introsort-pivot.diff (included by equal_keys.cpp, timing.cpp,
#                                         sort_patch_test.cpp and d1_equal_keys_check.cpp)
#   code/checks_libs/libcxx_introsort_copy.h   make_libcxx_copy.py from libc++ sort.h
#                                         (included by depth.cpp and cmp_check.cpp)
#   third_party/realsort_edits.diff       every edit of realsort_copies.h, as a diff (make_realsort.py)
#   third_party/bugzilla/pr*_dump.txt     the two GCC Bugzilla threads (dump_bugzilla.py)
# The other two headers of depth.cpp and cmp_check.cpp (gcc13_introsort_copy.h, msvc_sort_copy.h) are
# hand-written copies of GCC 13.3 and MSVC STL code; they are not distributed and not generated (README.md).
set -euo pipefail
TOP=$(cd "$(dirname "$0")/.." && pwd)
PY=${PY:-python3}
TP=$TOP/third_party
mkdir -p "$TP/sources" "$TP/libcxx" "$TP/msvc" "$TP/rust" "$TP/pdqsort" "$TP/bugzilla"
RAW=https://raw.githubusercontent.com
GCC_MASTER=462db733c853ed199c05f164ca95232505921d83     # gcc-mirror/gcc, 2026-11-26
LLVM_SORT=6efd62d3b09c0fd1445cb7c4e75ec41a6081b80a      # llvm/llvm-project, last change of sort.h before 2026-12-04
LLVM_ALGO=2e2d90b9866196182301576ce9488a0cb171b1ad      # llvm/llvm-project, last change of src/algorithm.cpp
MSVC=e1ed302683e5e822f663fbb0f44cee7e9ddc6af0           # microsoft/STL, last change of stl/inc/algorithm
RUST_QS=e9b0eeb99de66a2b85ecda546362b1dce9e7c9ba        # rust-lang/rust, unstable/quicksort.rs
RUST_UM=45e0fbf7c5ffa5b8d36f9708e3a735908c6f28b4        # rust-lang/rust, unstable/mod.rs
RUST_SM=a9ed451a901a163eb1872899a7b8ebabbd6b6ba7        # rust-lang/rust, slice/mod.rs
PDQ=b1ef26a55cdb60d236a5cb199c4234c704f46726            # orlp/pdqsort

fetch() {   # fetch URL OUT SHA256
  local url=$1 out=$2 sum=$3
  if [ -f "$out" ] && echo "$sum  $out" | sha256sum -c --status; then echo "ok (cached) ${out#$TOP/}"; return; fi
  curl -sS -L --fail -o "$out" "$url"
  if echo "$sum  $out" | sha256sum -c --status; then echo "ok ${out#$TOP/}"
  else echo "SHA-256 MISMATCH: $out (from $url)"; exit 1; fi
}

# GCC releases (Section 2.3, Table 3; make_realsort.py)
declare -A REL=(
  [4.4.7]=27ceb4d319fe2ee47bc2ca40f8674851d6dc56e234603c201e407978b33adcf5
  [4.5.0]=ce4071c608418fa9025cc0c8d033440b82e2659c579187f6c4f10e1d1f4db6eb
  [4.8.1]=95e667e901e0e654e911a074d5a76b2edb10d89a9dc892bddb2f34adfb1317a9
  [4.8.2]=db78f1769ffb5fc650e27311088bb185a16ae488ee6ebda2fb649818b4fc30aa
  [4.8.3]=5e3bbdbcd5568d204565af1db0918ba873fc59bf5b6edd9ec7d4e973959a9838
  [4.9.0]=4cdfd70e2de0ad6d14085096a9f6d2cd7718aa715e1ffbc530dfb8d3fb330365
  [13.3.0]=5d171b391df65fc178718d793f121c997942d0bdc4e713110bba08464c81b6bc )
for v in 4.4.7 4.5.0 4.8.1 4.8.2 4.8.3 4.9.0 13.3.0; do
  fetch "$RAW/gcc-mirror/gcc/releases/gcc-$v/libstdc++-v3/include/bits/stl_algo.h" "$TP/sources/stl_algo_$v.h" "${REL[$v]}"
done
# GCC master (the patch and its tests)
fetch "$RAW/gcc-mirror/gcc/$GCC_MASTER/libstdc++-v3/include/bits/stl_algo.h"    "$TP/sources/stl_algo_master.h"    4125d0384c7984ba6a9643aba920605d3e991f5f3dd6614c1b1f4fbebf190f0d
fetch "$RAW/gcc-mirror/gcc/$GCC_MASTER/libstdc++-v3/include/bits/ranges_algo.h" "$TP/sources/ranges_algo_master.h" ff72f398651c0c051f13590a72c43b4b9ecc45685164bc4ca30649ad8116b57a
fetch "$RAW/gcc-mirror/gcc/$GCC_MASTER/libstdc++-v3/include/bits/stl_heap.h"    "$TP/sources/stl_heap_master.h"    4c261066d6f240443adee7e557668f8ddfc4614b283c91be89f7b4e12b69d6f0
# libc++ and MSVC STL (Section 2.2, Table 2, Appendix G)
fetch "$RAW/llvm/llvm-project/$LLVM_SORT/libcxx/include/__algorithm/sort.h" "$TP/libcxx/sort.h"        7ec013fb40ff316c501ac294a9d52482189ff169de8afe24ba7b032bff1868ab
fetch "$RAW/llvm/llvm-project/$LLVM_ALGO/libcxx/src/algorithm.cpp"          "$TP/libcxx/algorithm.cpp" 0138ecbf4ffb62718b0ab580fcb05570ccd444486d3d88a0768447f6a665c6d0
fetch "$RAW/microsoft/STL/$MSVC/stl/inc/algorithm"                          "$TP/msvc/algorithm"       8645376470ca5ff2c59c1b72956fad781520c3e0ccf68d12ad3d9bf393a827ff
# Rust and pdqsort (Table 1; read only, nothing is generated from them)
fetch "$RAW/rust-lang/rust/$RUST_QS/library/core/src/slice/sort/unstable/quicksort.rs" "$TP/rust/quicksort.rs" b99b2c37f53ee7ac5a3baee454f876216b413c7a4cfb7d2382d9bdf36d9774d8
fetch "$RAW/rust-lang/rust/$RUST_UM/library/core/src/slice/sort/unstable/mod.rs"       "$TP/rust/mod.rs"       23fa044fde8d3542f5f298654923ed2426930373259e6f71670c75b80501cf9a
fetch "$RAW/rust-lang/rust/$RUST_SM/library/core/src/slice/mod.rs"                     "$TP/rust/slice_mod.rs" 825dab9166787f87e3895a214179d1978188746f81e397d75bff49ab0700f480
fetch "$RAW/orlp/pdqsort/$PDQ/pdqsort.h"                                               "$TP/pdqsort/pdqsort.h" 1916aff237fc7ecc638dec6397662334552a1b6f823fa65011a8dfe831237fc0

check() {   # check FILE SHA256 WHAT
  if echo "$2  $1" | sha256sum -c --status; then echo "ok $3"; else echo "SHA-256 MISMATCH: $3 ($1)"; exit 1; fi
}

# realsort_copies.h: run in third_party/ (the source directory name "sources" is written into the header)
( cd "$TP" && "$PY" -I "$TOP/code/sim/make_realsort.py" sources realsort_copies.h realsort_edits.diff > /dev/null )
mv "$TP/realsort_copies.h" "$TOP/code/sim/realsort_copies.h"
check "$TOP/code/sim/realsort_copies.h" 08d8ebb4283decf74ef1e7ca2ac988af77bcfcd4d25bfaa0eca3871fa997cdb3 "code/sim/realsort_copies.h"
check "$TP/realsort_edits.diff" e95e3c533e8ccc20121aa7efbb131103b87b3bcb8b94f494390d3d443159dcf4 "third_party/realsort_edits.diff"

# sort_patch_copies.h: master before and after patch/introsort-pivot.diff
W=$TP/patched; rm -rf "$W"; mkdir -p "$W/libstdc++-v3/include/bits"
cp "$TP/sources/stl_algo_master.h"    "$W/libstdc++-v3/include/bits/stl_algo.h"
cp "$TP/sources/ranges_algo_master.h" "$W/libstdc++-v3/include/bits/ranges_algo.h"
( cd "$W" && patch -s -p1 < "$TOP/patch/introsort-pivot.diff" )
( cd "$TP" && "$PY" -I "$TOP/code/patch/make_sort_patch_copies.py" sources/stl_algo_master.h \
    patched/libstdc++-v3/include/bits/stl_algo.h sources/ranges_algo_master.h \
    patched/libstdc++-v3/include/bits/ranges_algo.h sources/stl_heap_master.h sort_patch_copies.h > /dev/null )
mv "$TP/sort_patch_copies.h" "$TOP/code/patch/sort_patch_copies.h"
check "$TOP/code/patch/sort_patch_copies.h" f6600c70af8f70be6594549e7b67e0d286a7569fa84691b9c3450f26d579edbe "code/patch/sort_patch_copies.h"

# libcxx_introsort_copy.h
"$PY" -I "$TOP/code/checks_libs/make_libcxx_copy.py" "$TP/libcxx/sort.h" "$TOP/code/checks_libs/libcxx_introsort_copy.h" > /dev/null
check "$TOP/code/checks_libs/libcxx_introsort_copy.h" 167281760f5d77290e14cb1877f9adf9b81020f1936c7e602dd98f021065fd45 "code/checks_libs/libcxx_introsort_copy.h"

# GCC Bugzilla threads (live pages: no fixed checksum). The quotations in data/checks_libs/pr57916_quotes.txt
# must occur in the thread.
for b in 57916 58437; do
  if curl -sS -L --fail -o "$TP/bugzilla/bug$b.xml" "https://gcc.gnu.org/bugzilla/show_bug.cgi?ctype=xml&id=$b" \
     && "$PY" -I "$TOP/code/checks_libs/dump_bugzilla.py" "$TP/bugzilla/bug$b.xml" > "$TP/bugzilla/pr${b}_dump.txt"; then
    echo "ok third_party/bugzilla/pr${b}_dump.txt"
  else
    echo "WARNING: GCC Bugzilla $b could not be fetched or parsed (not needed to build or run anything)"
  fi
done
if [ -s "$TP/bugzilla/pr57916_dump.txt" ]; then
  "$PY" -I - "$TOP/data/checks_libs/pr57916_quotes.txt" "$TP/bugzilla/pr57916_dump.txt" <<'EOF'
import sys
quotes = open(sys.argv[1], encoding='utf-8').read().split('\n\n', 1)[1].strip().split('\n')
dump = open(sys.argv[2], encoding='utf-8').read()
missing = [q for q in quotes if q not in dump]
print('ok pr57916_quotes.txt: all %d quoted lines occur in the thread' % len(quotes) if not missing
      else 'WARNING: quoted lines not found in the thread: %r' % missing)
EOF
fi
for h in gcc13_introsort_copy.h msvc_sort_copy.h; do
  [ -f "$TOP/code/checks_libs/$h" ] || echo "note: code/checks_libs/$h is not generated by this script (README.md, \"Third-party sources\")"
done
echo "fetch_third_party.sh: done"
