"""Black-box checks against an independent list model. No packages required."""
import random
import subprocess
import sys
import unittest
from collections import Counter

PROGRAM = sys.argv.pop(1) if len(sys.argv) > 1 and sys.argv[1].startswith("./") else "./lru"
PROMPT = "Type an app name, :cache, :stats or :quit"
BAR = "-" * 25


class CacheTests(unittest.TestCase):
    def check_session(self, commands, *, newline=True, small_stack=False):
        cache = []
        hits, misses = Counter(), Counter()
        expected = [PROMPT]
        for name in commands:
            if name == ":quit":
                break
            if name == ":stats":
                for key in sorted(misses):
                    expected.append(f"{key} hits={hits[key]} misses={misses[key]}")
            elif name == ":cache":
                expected.append(BAR)
                for key in cache:
                    expected.extend([f"\t{key}\t", BAR])
            elif len(name.encode()) > 19:
                expected.append("Name too long")
            elif name:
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

        cmd = [PROGRAM]
        if small_stack:
            cmd = ["sh", "-c", 'ulimit -s 128 && exec "$1"', "test", PROGRAM]
        result = subprocess.run(cmd, input="\n".join(commands) + ("\n" if newline else ""),
                                text=True, stdout=subprocess.PIPE, check=True, timeout=20)
        self.assertEqual(result.stdout.splitlines(), expected)

    def test_promote_and_revisit_evicted_app(self):
        self.check_session(list("ABCDEAF") + [":cache", ":stats", "B", ":cache", ":stats"])

    def test_two_child_root_eviction(self):
        self.check_session(list("DBFACE") + [":cache", "E", "C", ":cache", ":stats"])

    def test_names_and_quit(self):
        self.check_session(["", ":cache", ":stats", "a", "A", "two words", "a" * 19,
                            "b" * 20, "x" * 500, "A", ":cache", ":stats", ":quit", "ignored"])

    def test_eof_without_newline(self):
        self.check_session(["A", "A"], newline=False)

    def test_random_trace(self):
        rng = random.Random(42)
        names = list("ABCDEAF") + [str(rng.randrange(16)) for _ in range(10000)]
        self.check_session(names + [":cache", ":stats", ":quit"])

    def test_sorted_history(self):
        names = [f"{i:04d}" for i in range(1, 4001)]
        # Sanitizers manage their own stack. Use the normal limit for that build.
        self.check_session(names + [":stats", ":cache"],
                           small_stack=sys.platform.startswith("linux") and PROGRAM == "./lru")


if __name__ == "__main__":
    unittest.main(verbosity=2)
