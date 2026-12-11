.SUFFIXES: .c
SHELL ?= /bin/sh
SRCS_DIR ?= src
BUILD_DIR ?= build
BIN_DIR ?= bin

CC ?= cc
CFLAGS ?=
CPPFLAGS ?= -E -Wall -Wextra
LDFLAGS ?=
LDLIBS ?=
UTILS := $(notdir $(patsubst %/,%,$(wildcard $(SRCS_DIR)/*/)))

.PHONY : all clean debug distclean $(UTILS)
all : $(addprefix $(BIN_DIR)/,$(UTILS))

define UTIL_template
$(1)_SRCS := $$(wildcard $(SRCS_DIR)/$(1)/*.c)
$(1)_OBJS := $$(patsubst $(SRCS_DIR)/$(1)/%.c,$(BUILD_DIR)/$(1)/%.o,$$($(1)_SRCS))

$(BIN_DIR)/$(1): $$($(1)_OBJS) | $(BIN_DIR)
	$$(CC) $$(LDFLAGS) $$^ $$(LDLIBS) -o $$@

$(BUILD_DIR)/$(1)/%.o: $(SRCS_DIR)/$(1)/%.c | $(BUILD_DIR)/$(1)
	$$(CC) $$(CFLAGS) -MMD -MP -c $$< -o $$@

$(BUILD_DIR)/$(1):
	mkdir -p $$@

# Make foo only builds foo
$(1): $(BIN_DIR)/$(1)
endef
$(foreach u,$(UTILS),$(eval $(call UTIL_template,$(u))))

$(BIN_DIR):
	mkdir -p $@

distclean :
	rm -r $(BIN_DIR)
clean :
	rm -r $(BUILD_DIR)

debug : CFLAGS += -g -O0 -fsanitize=address,undefined
debug : $(OBJECTS) $(TARGET)

# find dependencies
-include $(shell find $(BUILDDIR) -name '*.d' 2>/dev/null)
