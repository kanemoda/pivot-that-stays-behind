#!/usr/bin/env python3
r"""Check numbers/NUMBERS.md against paper/paper.tex and the source files.

For every row of the table in NUMBERS.md:
  1. the printed number occurs in paper/paper.tex;
  2. every source value occurs in its source file (paths relative to the repository root, the folder above numbers/);
  3. the source value, or the formula evaluated on the source values, rounds to the printed number.

Row format: | # | printed | where | source file | source value | formula |
  - Direct rows: one source file and one source value, formula empty.
  - Derived rows: "a: path; b: path" and "a = value; b = value", and a Python formula in a, b, ...
  - A source value may carry context: "{{x}}" marks the number x inside a longer text; the text without
    the braces must occur in the file.
  - Printed forms: 3.3691, -0.2851, 1{,}548{,}384, 15.9798(18) (standard error in units of the last digit),
    \tfrac{30}{17}, 35/34, 2\cdot10^6, 10^{13}, A--B (a range; the formula gives a pair).
  - Rounding is half-up to the number of decimals printed; fractions must agree exactly.
Usage: python3 numbers/check_numbers.py [NUMBERS.md]   (any working directory; exit code 0 iff every row passes)
"""
import math
import re
import sys
from decimal import Decimal, ROUND_HALF_UP, getcontext
from fractions import Fraction
from pathlib import Path

getcontext().prec = 60
HERE = Path(__file__).resolve().parent
TOP = HERE.parent

MARK = re.compile(r'\{\{(.*?)\}\}')


def unmark(v):
    return MARK.sub(lambda m: m.group(1), v)


def marked(v):
    m = MARK.search(v)
    return m.group(1) if m else v


def occurs(text, s):
    pat = r'(?<![0-9])(?<![0-9]\.)' + re.escape(s) + r'(?![0-9])(?!\.[0-9])'
    return re.search(pat, text) is not None


def clean(s):
    s = s.strip().strip('`').strip()
    s = s.replace('$', '').replace('\\,', '').replace('{,}', '').replace('\u2212', '-')
    s = s.replace('\\%', '').replace('%', '')
    return s.strip()


def decimals_of(t):
    t = t.lstrip('-')
    return len(t.split('.')[1]) if '.' in t else 0


def parse_printed(s):
    """Return (kind, value, decimals, se) for a printed number."""
    s = clean(s)
    m = re.fullmatch(r'(.+?)--(.+)', s)
    if m:
        a, b = parse_printed(m.group(1)), parse_printed(m.group(2))
        return ('range', (a, b), None, None)
    m = re.fullmatch(r'(-?\d+(?:\.\d+)?)\((\d+)\)', s)
    if m:
        d = decimals_of(m.group(1))
        return ('dec', Decimal(m.group(1)), d, Decimal(m.group(2)).scaleb(-d))
    m = re.fullmatch(r'\\[td]?frac(\{\d+\}|\d)(\{\d+\}|\d)', s)
    if m:
        return ('frac', Fraction(int(m.group(1).strip('{}')), int(m.group(2).strip('{}'))), None, None)
    m = re.fullmatch(r'(-?\d+)/(\d+)', s)
    if m:
        return ('frac', Fraction(int(m.group(1)), int(m.group(2))), None, None)
    m = re.fullmatch(r'(-?\d+(?:\.\d+)?)\\cdot\s*(10|2)\^\{?(-?\d+)\}?', s)
    if m:
        a, base, e = m.group(1), int(m.group(2)), int(m.group(3))
        if base == 10:
            return ('dec', Decimal(a).scaleb(e), decimals_of(a) - e, None)
        return ('frac', Fraction(Decimal(a)) * Fraction(base) ** e, None, None)
    m = re.fullmatch(r'(10|2)\^\{?(-?\d+)\}?', s)
    if m:
        return ('frac', Fraction(int(m.group(1))) ** int(m.group(2)), None, None)
    m = re.fullmatch(r'-?\d+(?:\.\d+)?', s)
    if m:
        return ('dec', Decimal(s), decimals_of(s), None)
    raise ValueError('cannot parse printed number %r' % s)


def parse_source(v):
    """Return (value, se) for a source value as written (se may be None)."""
    s = clean(marked(v))
    s = re.sub(r'(?<=\d),(?=\d{3}\b)', '', s)          # 1,045,912,608 -> 1045912608
    m = re.fullmatch(r'(-?\d+(?:\.\d+)?)\s*\(\s*(?:se\s+)?(\d+(?:\.\d+)?)\s*\)', s)
    if m:
        return Fraction(Decimal(m.group(1))), Fraction(Decimal(m.group(2)))
    kind, val, _, se = parse_printed(s)
    if kind == 'range':
        raise ValueError('range as source value: %r' % v)
    if kind == 'dec':
        return Fraction(val), (Fraction(se) if se is not None else None)
    return val, None


def to_decimal(x):
    if isinstance(x, Fraction):
        return Decimal(x.numerator) / Decimal(x.denominator)
    if isinstance(x, int):
        return Decimal(x)
    return Decimal(repr(float(x)))


def rounds_to(x, d, target):
    q = Decimal(1).scaleb(-d)
    return to_decimal(x).quantize(q, rounding=ROUND_HALF_UP) == target.quantize(q)


def compare(printed, value):
    """value: number, or (number, se) pair, or pair of numbers for a range."""
    kind, val, d, se = printed
    if kind == 'range':
        if not (isinstance(value, tuple) and len(value) == 2):
            return False, 'range needs a pair'
        ok1, w1 = compare(val[0], value[0])
        ok2, w2 = compare(val[1], value[1])
        return ok1 and ok2, w1 + ' ' + w2
    vse = None
    if isinstance(value, tuple):
        value, vse = value
    if kind == 'frac':
        if isinstance(value, Fraction):
            ok = value == val
        else:
            ok = abs(float(value) - float(val)) <= 1e-12 * max(1.0, abs(float(val)))
        return ok, 'exact %s vs %s' % (val, value)
    ok = rounds_to(value, d, val)
    why = '%s -> %s' % (to_decimal(value), val)
    if se is not None:
        if vse is None:
            return False, 'printed has a standard error, source has none'
        ok = ok and rounds_to(vse, d, se)
        why += ', se %s -> %s' % (to_decimal(vse), se)
    return ok, why


SAFE = {'log': lambda x: math.log(float(x)), 'sqrt': lambda x: math.sqrt(float(x)),
        'min': min, 'max': max, 'abs': abs, 'F': Fraction, 'round': round}


def split_cells(line):
    cells = [c.strip() for c in line.strip().strip('|').split('|')]
    return cells


def main():
    numbers = Path(sys.argv[1]) if len(sys.argv) > 1 else HERE / 'NUMBERS.md'
    paper = (TOP / 'paper' / 'paper.tex').read_text(encoding='utf-8')
    cache = {}

    def text_of(path):
        if path not in cache:
            cache[path] = (TOP / path).read_text(encoding='utf-8', errors='replace')
        return cache[path]

    rows = [l for l in numbers.read_text(encoding='utf-8').split('\n')
            if re.match(r'^\|\s*\d+\s*\|', l)]
    fails = 0
    for line in rows:
        c = split_cells(line)
        if len(c) != 6:
            print('FAIL (format) %s' % line)
            fails += 1
            continue
        num, printed_s, where, files_s, values_s, formula = c
        printed_s = printed_s.strip('`')
        formula = formula.strip('`')
        errs = []
        if not occurs(paper, printed_s):
            errs.append('printed %r not in paper/paper.tex' % printed_s)
        try:
            printed = parse_printed(printed_s)
        except ValueError as e:
            errs.append(str(e))
            printed = None
        if formula:
            files = dict(x.split(': ', 1) for x in files_s.split('; '))
            vals = dict(x.split(' = ', 1) for x in values_s.split('`; '))
            env = {}
            for name, v in vals.items():
                name, v = name.strip('`'), v.strip('`')
                path = files.get(name)
                if path is None:
                    errs.append('no file for %s' % name)
                    continue
                if not occurs(text_of(path), unmark(v)):
                    errs.append('%s = %r not in %s' % (name, unmark(v), path))
                try:
                    x, _ = parse_source(v)
                    env[name] = x
                except ValueError as e:
                    errs.append(str(e))
            try:
                value = eval(formula, {'__builtins__': {}}, dict(SAFE, **env))
            except Exception as e:  # noqa: BLE001
                errs.append('formula error: %s' % e)
                value = None
        else:
            v = values_s.strip('`')
            if not occurs(text_of(files_s), unmark(v)):
                errs.append('%r not in %s' % (unmark(v), files_s))
            try:
                x, se = parse_source(v)
                value = (x, se) if se is not None else x
            except ValueError as e:
                errs.append(str(e))
                value = None
        why = ''
        if printed is not None and value is not None:
            ok, why = compare(printed, value)
            if not ok:
                errs.append('does not round: ' + why)
        if errs:
            fails += 1
            print('FAIL #%s %s: %s' % (num, printed_s, '; '.join(errs)))
    print('%d rows checked, %d failed' % (len(rows), fails))
    print('PASS' if fails == 0 else 'FAILED')
    return 0 if fails == 0 else 1


if __name__ == '__main__':
    sys.exit(main())
