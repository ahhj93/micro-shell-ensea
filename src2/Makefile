FLAGS = -Wall -Wextra -g
BINS = $(basename $(wildcard *.c))

RELEASE_SRC = q6.c
RELEASE_FLAGS = -Wall -Wextra -O2 -static -s
RELEASE_BINS = enseash-linux-x86_64 enseash-linux-i386 enseash-linux-arm64

all: $(BINS)

%: %.c
	gcc $(FLAGS) $< -o $@

release: $(RELEASE_BINS)

enseash-linux-x86_64: $(RELEASE_SRC)
	gcc $(RELEASE_FLAGS) $< -o $@

enseash-linux-i386: $(RELEASE_SRC)
	i686-linux-gnu-gcc $(RELEASE_FLAGS) $< -o $@

enseash-linux-arm64: $(RELEASE_SRC)
	aarch64-linux-gnu-gcc $(RELEASE_FLAGS) $< -o $@

clean:
	rm -f $(BINS) $(RELEASE_BINS)

.PHONY: all release clean
