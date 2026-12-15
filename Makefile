FLAGS = -Wall -Wextra -g
RELEASE_FLAGS = -Wall -Wextra -O2 -static -s

SRC = $(wildcard src/*.c)
HEADERS = $(wildcard include/*.h)

all: enseash

# Compile every .c of src/ into one executable
enseash: $(SRC) $(HEADERS)
	gcc $(FLAGS) -Iinclude $(SRC) -o $@

# Static binaries for three architectures
release: $(SRC) $(HEADERS)
	gcc $(RELEASE_FLAGS) -Iinclude $(SRC) -o enseash-linux-x86_64
	i686-linux-gnu-gcc $(RELEASE_FLAGS) -Iinclude $(SRC) -o enseash-linux-i386
	aarch64-linux-gnu-gcc $(RELEASE_FLAGS) -Iinclude $(SRC) -o enseash-linux-arm64

clean:
	rm -f enseash enseash-linux-*

.PHONY: release clean
