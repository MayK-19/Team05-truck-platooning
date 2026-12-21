"""Makes the tables for docs/06-openmp-performance.md from the raw files.
Run:  python3 tools/openmp_bench/summary.py <output folder>
"""
import csv
import re
import sys
from collections import defaultdict
from statistics import median

folder = sys.argv[1]


def karp_flatt(speedup, n):
    """Serial fraction that would explain the measured speed-up."""
    return (1 / speedup - 1 / n) / (1 - 1 / n)


runs = defaultdict(list)
for line in open(f'{folder}/baseline.txt', encoding='utf-8'):
    m = re.match(r'threads=(\d+)\s+time=([\d.]+)', line)
    if m:
        runs[int(m[1])].append(float(m[2]))
print('### Unchanged baseline program\n')
print('| Threads | Median [s] | Min to max [s] | Speed-up | Efficiency | Karp-Flatt |')
print('|---|---|---|---|---|---|')
for n, t in sorted(runs.items()):
    s = median(runs[1]) / median(t)
    kf = f'{karp_flatt(s, n):.3f}' if n > 1 else '-'
    print(f'| {n} | {median(t):.3f} | {min(t):.3f} to {max(t):.3f} | {s:.2f} | {s / n:.0%} | {kf} |')

total, loop = defaultdict(list), defaultdict(list)
for r in csv.DictReader(open(f'{folder}/timings.csv', encoding='utf-8')):
    key = int(r['trucks']), int(r['steps']), int(r['threads'])
    total[key].append(float(r['total_s']))
    loop[key].append(float(r['loop_s']))
sizes = sorted({k[:2] for k in total})

print('\n### Speed-up for different platoon sizes (against 1 thread)\n')
print('| Trucks | Steps | Sequential [s] | 1 thread [s] | 2 | 4 | 8 | Parallel part p |')
print('|---|---|---|---|---|---|---|---|')
for size in sizes:
    t = {n: median(total[(*size, n)]) for n in (0, 1, 2, 4, 8)}
    p = median(a / b for a, b in zip(loop[(*size, 1)], total[(*size, 1)]))
    ups = ' | '.join(f'{t[1] / t[n]:.2f}' for n in (2, 4, 8))
    print(f'| {size[0]} | {size[1]} | {t[0]:.4f} | {t[1]:.4f} | {ups} | {p:.4f} |')

print('\n### Time of one step\n')
print('| Trucks | 1 thread [us] | 2 [us] | 4 [us] | 8 [us] | 1 thread, per truck [ns] |')
print('|---|---|---|---|---|---|')
for size in sizes:
    cells = ' | '.join(f'{median(total[(*size, n)]) / size[1] * 1e6:.2f}' for n in (1, 2, 4, 8))
    each = median(total[(*size, 1)]) / size[0] / size[1] * 1e9
    print(f'| {size[0]} | {cells} | {each:.2f} |')
