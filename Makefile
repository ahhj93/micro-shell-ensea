FLAGS = -Wall -Wextra -g
BINS = $(basename $(wildcard *.c))

all: $(BINS)

%: %.c
	gcc $(FLAGS) $< -o $@

clean:
	rm -f $(BINS)
