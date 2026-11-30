CC ?= cc
CFLAGS ?= -O3 -std=c99 -Wall -Wextra
all: example test_blaze
example: examples/example.c blaze.h
	$(CC) $(CFLAGS) examples/example.c -o example
test_blaze: tests/test_blaze.c blaze.h
	$(CC) $(CFLAGS) tests/test_blaze.c -o test_blaze
test: all
	./example && ./test_blaze
bench: bench/blaze-vs-snappy.cc blaze.h
	$(CXX) -O3 -std=c++17 -I. bench/blaze-vs-snappy.cc -lsnappy -o blaze-bench
clean:
	rm -f example test_blaze blaze-bench
.PHONY: all test bench clean
