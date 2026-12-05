# Licences

Copyright 2026 Efe Deniz Bağlar, except where stated below.

| part of this repository | licence |
|---|---|
| The paper: `paper/paper.tex`, `paper/paper.pdf` | CC BY 4.0 |
| The data and documents: everything in `data/`, `numbers/NUMBERS.md`, `numbers/technical_note.tex`, `README.md` | CC BY 4.0, except `data/checks_libs/pr57916_quotes.txt` (below) |
| The code: everything in `code/`, `build.sh`, `numbers/check_numbers.py` | MIT, except `code/sim/equal_keys.cpp` (below) |
| The patch: `patch/introsort-pivot.diff` | GPL-3.0-or-later WITH GCC-exception-3.1 |

## CC BY 4.0 (paper, data and documents)

Creative Commons Attribution 4.0 International. Legal code:
https://creativecommons.org/licenses/by/4.0/legalcode

## MIT (code)

```
MIT License

Copyright (c) 2026 Efe Deniz Bağlar

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

## GPL-3.0-or-later WITH GCC-exception-3.1 (the patch)

`patch/introsort-pivot.diff` modifies files of the GNU C++ Library (libstdc++), which are licensed under the GNU
General Public License, version 3 or later (https://www.gnu.org/licenses/gpl-3.0.html), with the GCC Runtime
Library Exception, version 3.1 (https://www.gnu.org/licenses/gcc-exception-3.1.html). The patch is licensed in
the same way.

## Exceptions

- `code/sim/equal_keys.cpp` contains instrumented copies of two functions of libstdc++ (GCC master),
  `__introsort_loop` and `__sort`, before and after the patch, with one counter added. Those copies are
  licensed under GPL-3.0-or-later WITH GCC-exception-3.1, and so is the file as a whole; the parts written by
  the author may also be used under the MIT licence above.
- `data/checks_libs/pr57916_quotes.txt` quotes eight short lines from a public GCC Bugzilla entry
  (PR 57916, comment 0, by Alexey Tourbin). The quotations are not covered by the licences of this repository.
- Some scripts contain short identifiers and one-line code patterns from libstdc++ or libc++, which they use
  to locate and edit the code they copy out of downloaded sources (`code/sim/make_realsort.py`,
  `code/patch/make_sort_patch_copies.py`, `code/checks_libs/make_libcxx_copy.py`; the last also writes a
  few lines of shims and an entry function modelled on libc++).
- Files that `code/fetch_third_party.sh` downloads or generates (`third_party/`, `code/sim/realsort_copies.h`,
  `code/patch/sort_patch_copies.h`, `code/checks_libs/libcxx_introsort_copy.h`) are not part of this repository
  and keep the licences of their sources: GCC's libstdc++ (GPL-3.0-or-later WITH GCC-exception-3.1), LLVM's
  libc++ and Microsoft's STL (Apache-2.0 WITH LLVM-exception), Rust (MIT OR Apache-2.0), pdqsort (zlib).
Full texts: GPL v3 in COPYING3, GCC Runtime Library Exception 3.1 in COPYING.RUNTIME.html.
