CPPFLAGS += -Iinclude

CFLAGS += -std=c11 \
          -Wall \
          -Wextra \
          -Wpedantic \
          -Wconversion \
          -Wshadow \
          -Wstrict-prototypes \
          -Wmissing-prototypes \
          -O0 \
          -g

ifeq ($(SANITIZE),1)
BUILD_DIR := build/sanitize
CFLAGS += -fsanitize=address,undefined \
          -fno-omit-frame-pointer \
          -fno-sanitize-recover=all
LDFLAGS += -fsanitize=address,undefined
else
BUILD_DIR := build/debug
endif

LIB_SRCS := $(wildcard src/*.c)
TEST_SRCS := $(wildcard tests/test_*.c)

LIB_OBJS := $(patsubst %.c,$(BUILD_DIR)/obj/%.o,$(LIB_SRCS))
TEST_OBJS := $(patsubst %.c,$(BUILD_DIR)/obj/%.o,$(TEST_SRCS))

TEST_BINS := $(patsubst tests/%.c,$(BUILD_DIR)/tests/%,$(TEST_SRCS))

DEPS := $(LIB_OBJS:.o=.d) $(TEST_OBJS:.o=.d)

.PHONY: all test test-sanitize clean

all: $(TEST_BINS)

test: all
	@set -e; for t in $(TEST_BINS); do \
		echo "Running $$t"; \
		"$$t"; \
	done

test-sanitize:
	ASAN_OPTIONS=detect_leaks=1:halt_on_error=1 \
	UBSAN_OPTIONS=halt_on_error=1 \
	$(MAKE) SANITIZE=1 test

$(TEST_BINS): $(BUILD_DIR)/tests/%: $(BUILD_DIR)/obj/tests/%.o $(LIB_OBJS)
	mkdir -p $(@D)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(BUILD_DIR)/obj/%.o: %.c
	mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

clean:
	rm -rf build

-include $(DEPS)
