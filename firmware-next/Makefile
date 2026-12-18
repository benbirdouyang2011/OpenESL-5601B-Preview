CC ?= cc
CFLAGS ?= -std=c99 -Wall -Wextra -Werror -pedantic -O2
CPPFLAGS += -Iinclude
SRC := src/esl.c src/clock.c src/esl_link.c src/panel_map.c
.PHONY: all test sanitize clean
all: test
build/test_core: $(SRC) tests/test_core.c include/esl.h include/esl_link.h include/panel_map.h
	mkdir -p build
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SRC) tests/test_core.c -o $@
test: build/test_core
	./build/test_core
sanitize:
	mkdir -p build
	$(CC) $(CPPFLAGS) -std=c99 -g -Wall -Wextra -Werror -fsanitize=address,undefined $(SRC) tests/test_core.c -o build/test_core_asan
	./build/test_core_asan
clean:
	rm -rf build
