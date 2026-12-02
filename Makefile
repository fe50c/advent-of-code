rawdays := one two three four five six seven eight nine ten eleven twelve
dayfiles := $(wildcard $(addsuffix .c,$(addprefix src/,$(rawdays))))
days := $(notdir $(basename $(dayfiles)))
CFLAGS := -march=znver3 -mtune=znver3 -O3 -pipe -Wp,-D_FORTIFY_SOURCE=3 -Ilibs/

.PHONY: run
run: all
	$(foreach day,$(days),./build/$(day))

.PHONY: all
all: $(days)

.PHONY: $(days)
$(days): %: build/%

build/$(days): build/%: src/%.c
	@-mkdir -p build
	$(CC) $(CFLAGS) src/$(@F).c -o $@
