# Least recently used cache in C

The simulator keeps five application names in recency order. A hit moves the existing node to the front. A miss inserts a new node and evicts the tail if the cache is full. A separate tree preserves each application's hit and miss counts after eviction.

## Build and try it

```sh
cc -std=c11 -Wall -Wextra lru.c -o lru
printf 'A\nB\nC\nD\nE\nA\nF\n:cache\n:stats\n:quit\n' | ./lru
```

The second request for A moves it to the front. F then evicts B, leaving **F, A, E, D, C** from most to least recent. A has one hit and one miss.

For interactive use, run `./lru`. Enter one case-sensitive application name per line, up to 19 bytes. Use `:cache` for recency order, `:stats` for the alphabetical summary and `:quit` to exit.

## Check the implementation

Run `python3 test_lru.py` after compiling with the default capacity. The test compares each hit, miss and eviction plus the final usage counts against a Python list model for 10,007 requests.

## Design and source history

- The doubly linked list supports constant-time removal and promotion once the node is known.
- The cache index and usage records use unbalanced binary search trees. Lookup cost depends on tree height and can grow linearly for sorted input.
- [Code](Code) preserves the incomplete coursework excerpt, which ends inside a lookup function. [lru.c](lru.c) is a reconstructed runnable version with a new command loop, bounds checks and cleanup.

## Author

Markand Joshi, Nirma University
