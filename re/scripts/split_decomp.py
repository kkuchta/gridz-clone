"""Split re/decomp/raw/all.c into one file per C++ class (re/decomp/by_class/<Class>.c).

Free functions go to _free.c, unnamed FUN_ functions to _unnamed.c.
Usage: python3 -I re/scripts/split_decomp.py re/decomp/raw/all.c re/decomp/by_class
"""
import os, re, sys
from collections import defaultdict

src, outdir = sys.argv[1], sys.argv[2]
os.makedirs(outdir, exist_ok=True)
text = open(src, encoding='utf-8', errors='replace').read()
chunks = re.split(r'\n(?=// ==== )', text)
groups = defaultdict(list)
for ch in chunks:
    m = re.match(r'// ==== (\S+) @', ch)
    if not m:
        continue
    name = m.group(1).lstrip('.')
    cm = re.search(r'__(\d+)([A-Za-z_]\w*?)F', name)
    if name.startswith('FUN_'):
        key = '_unnamed'
    elif cm and len(cm.group(2)) >= int(cm.group(1)):
        key = cm.group(2)[:int(cm.group(1))]
    else:
        key = '_free'
    groups[key].append(ch.strip() + '\n')
for key, fns in groups.items():
    with open(os.path.join(outdir, key + '.c'), 'w') as f:
        f.write('\n\n'.join(fns))
print(len(groups), 'files')
