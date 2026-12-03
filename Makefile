rawdays := one two three four five six seven eight nine ten eleven twelve
dayfiles := $(wildcard $(addsuffix .c,$(addprefix src/,$(rawdays))))
days := $(notdir $(basename $(dayfiles)))
tab := $(shell printf '\011')

CFLAGS := -march=znver3 -mtune=znver3 -O3 -pipe -Ilibs/

define newline


endef


define runner =
run: all
	$(foreach day,$(days),$(newline)$(tab)./build/$(day))

endef

.PHONY: run
$(eval $(call runner))

.PHONY: all
all: $(days)

.PHONY: $(days)
$(days): %: build/%

$(addprefix build/,$(days)): build/%: src/%.c
	@-mkdir -p build
	$(CC) $(CFLAGS) src/$(@F).c -o $@
