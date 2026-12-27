"""Compare the C program with an independent, deterministic LRU model."""
import random
import subprocess
from collections import Counter

rng = random.Random(42)
names = list("ABCDEAF") + [str(rng.randrange(16)) for _ in range(10000)]
cache = []
hits, misses = Counter(), Counter()
expected = ["Type an app name, :cache, :stats or :quit"]
for name in names:
    if name in cache:
        hits[name] += 1
        expected.append("HIT " + name)
        cache.remove(name)
    else:
        misses[name] += 1
        expected.append("MISS " + name)
        if len(cache) == 5:
            expected.append("EVICT " + cache.pop())
    cache.insert(0, name)
for name in sorted(set(names)):
    expected.append(f"{name} hits={hits[name]} misses={misses[name]}")
result = subprocess.run(["./lru"], input="\n".join(names + [":stats", ":quit", ""]),
                        text=True, stdout=subprocess.PIPE, check=True, timeout=10)
assert result.stdout.splitlines() == expected, "LRU event or usage summary mismatch"
print(f"PASS: {len(names)} accesses and {len(set(names))} usage records")
