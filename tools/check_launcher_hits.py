"""Launcher controls that would do nothing when clicked.

Each control registers what a click does when it is drawn (launcher_doa main.cpp, struct Hit): button(), segmented(),
on_off() and drop_list() take the action as a required argument, so the compiler refuses one without. What is left to
check is a hit registered by hand (g_hits.push_back) without an action: allowed only for kHitNone (an area that takes the
click and does nothing) or with an explicit nullptr and a comment saying what handles it instead (a slider: dragged).

Usage: python -I tools/check_launcher_hits.py launcher_doa/src/main.cpp   (exit status 1: some found)
"""
import re
import sys

src = open(sys.argv[1], encoding='utf-8').read()
bad = []
for m in re.finditer(r'g_hits\.push_back\(\{(.*?)\}\);', src, re.S):
    body = m.group(1)
    first = body.split(',', 1)[0].strip()
    line = src.count('\n', 0, m.start()) + 1
    # {id, rect} with nothing after the rectangle: no action
    depth, parts, cur = 0, [], ''
    for ch in body:
        if ch in '{([':
            depth += 1
        elif ch in '})]':
            depth -= 1
        if ch == ',' and depth == 0:
            parts.append(cur)
            cur = ''
        else:
            cur += ch
    parts.append(cur)
    if len(parts) < 3 and first != 'kHitNone':
        bad.append('%d: %s' % (line, ' '.join(body.split())[:80]))
print('hits registered by hand without an action:', bad or 'none')
sys.exit(1 if bad else 0)
