CFLAGS ?= -O2
WARN = -std=c11 -Wall -Wextra -Wpedantic -Werror
.PHONY: test sanitize clean

lru: lru.c
	$(CC) $(CFLAGS) $(WARN) $< -o $@

test: lru
	python3 test_lru.py

sanitize: lru.c
	$(CC) $(WARN) -g -O1 -fsanitize=address,undefined -fno-omit-frame-pointer -no-pie $< -o lru-sanitize
	UBSAN_OPTIONS=halt_on_error=1 python3 test_lru.py ./lru-sanitize

clean:
	rm -f lru lru-sanitize
