# LRU cache simulator in C

The simulator keeps the five most recently used applications in memory. It tracks hits and misses for every application seen during the session, including applications that have been evicted.

[Runnable C source](lru.c) · [Test suite](test_lru.py) · [Original coursework excerpt](Code)

## Try a cache eviction

Build with Make and a C11 compiler, then send one application name per line.

```sh
make
printf 'A\nB\nC\nD\nE\nA\nF\n:cache\n:stats\n:quit\n' | ./lru
```

| Request | Event | Most recent to least recent |
|---|---|---|
| A through E | Five misses fill the cache | E, D, C, B, A |
| A | Hit moves A to the front | A, E, D, C, B |
| F | Miss evicts B | F, A, E, D, C |

B still appears in the usage summary with one miss. Request B again and its miss count becomes two.

For interactive use, run `./lru`. Names are case-sensitive and limited to 19 bytes. Spaces count toward that limit. Empty lines are ignored. Use `:cache` for recency order, `:stats` for alphabetical usage counts and `:quit` to exit.

## How it works

- A doubly linked list keeps the most recent application at the head and the eviction candidate at the tail. Moving a known node takes O(1) time.
- A binary search tree maps cached names to list nodes. Its size is bounded by the five cache slots.
- A second binary search tree stores one record per distinct name. Each record links to the next name alphabetically. Lookup, printing and cleanup use constant call-stack space for this history.

With N distinct names, the history occupies O(N) space. Printing the summary takes O(N) time. Sorted input can skew the unbalanced tree, so a single lookup can still take O(N) time.

## Run the checks

Python 3 runs six tests against an independent list model using only the standard library. The sanitizer build targets Linux with GCC.

```sh
make test
make sanitize
make clean
```

The tests cover eviction and re-entry, removal of a tree root with two children, input limits, end-of-file handling, a seeded sequence of 10,007 requests and 4,000 sorted names. The normal Linux build runs the sorted case with a 128 KiB stack to catch regressions in history traversal.

## Source history

Markand Joshi · Nirma University

The archived coursework file ends mid-function. The runnable reconstruction completes the cache operations and adds a command loop, input checks, iterative usage tracking and cleanup.
