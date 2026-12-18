"""Checks the documentation:
   1. every relative link in a markdown file points to an existing file
   2. every .drawio file has a matching .svg and the other way round
Run:  python3 tools/check_docs.py
"""
import glob
import os
import re
import sys

problems = []

for md in ['README.md', 'CONTRIBUTING.md'] + glob.glob('docs/**/*.md', recursive=True):
    if not os.path.exists(md):
        continue
    text = open(md, encoding='utf-8').read()
    for m in re.finditer(r'\]\(([^)#\s]+)(#[^)]*)?\)', text):
        target = m.group(1)
        if target.startswith(('http://', 'https://', 'mailto:')):
            continue
        if not os.path.exists(os.path.join(os.path.dirname(md), target)):
            problems.append(f'{md}: broken link -> {target}')

for d in glob.glob('docs/**/*.drawio', recursive=True):
    if not os.path.exists(d[:-len('.drawio')] + '.svg'):
        problems.append(f'{d}: no matching .svg (export it from draw.io)')
for s in glob.glob('docs/**/*.svg', recursive=True):
    if not os.path.exists(s[:-len('.svg')] + '.drawio'):
        problems.append(f'{s}: no matching .drawio source')

if problems:
    print('\n'.join(problems))
    sys.exit(1)
print('docs OK')
