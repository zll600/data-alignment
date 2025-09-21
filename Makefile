CC = clang
CFLAGS = -Wall -Wextra -O2 -std=c23
TARGETS = alignment_basics alignment_performance alignment_packing

all: $(TARGETS)

alignment_basics: alignment_basics.c
	$(CC) $(CFLAGS) -o $@ $<

alignment_performance: alignment_performance.c
	$(CC) $(CFLAGS) -o $@ $<

alignment_packing: alignment_packing.c
	$(CC) $(CFLAGS) -o $@ $<

run: all
	@echo "=== Running alignment_basics ==="
	./alignment_basics
	@echo "\n=== Running alignment_performance ==="
	./alignment_performance
	@echo "\n=== Running alignment_packing ==="
	./alignment_packing

clean:
	rm -f $(TARGETS)

.PHONY: all run clean