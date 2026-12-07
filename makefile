CC = gcc

# Configuration generale

N ?= 2
OPT ?= -O0
EXTRA ?=
CHRONO ?= 1

# Configuration de la validation

VALIDATION_SAMPLES ?= 10
VALIDATION_SEED ?= 42

# Configuration du benchmark

WARMUP ?= 300
REPETITIONS ?= 1000
SAMPLES ?= 30
SEED ?= 123

# Options de compilation

CFLAGS = -std=c99 -Wall -Wextra -pedantic $(OPT) $(EXTRA)

CPPFLAGS = -DMAT_DIM=$(N) \
           -DVALIDATION_SAMPLES=$(VALIDATION_SAMPLES) \
           -DVALIDATION_SEED=$(VALIDATION_SEED) \
           -DBENCH_WARMUP=$(WARMUP) \
           -DBENCH_REPETITIONS=$(REPETITIONS) \
           -DBENCH_SAMPLES=$(SAMPLES) \
           -DBENCH_SEED=$(SEED) \
           -DCHRONO_MODE=$(CHRONO)

LDLIBS = -lflint

# Identification de la configuration de compilation

CONFIG_ID := $(shell printf '%s\n' "$(CC)" "$(CFLAGS)" "$(CPPFLAGS)" | sha256sum | cut -c1-16)

# Repertoires

BUILD_DIR = build/N$(N)_$(CONFIG_ID)
BIN_DIR = bin

TARGET = $(BIN_DIR)/test_calcul

# Fichiers sources

SOURCES = main.c \
          algorithmes.c \
          utilitaires.c \
          reference.c \
          validation.c \
          benchmark.c \
          donnees.c

OBJECTS = $(SOURCES:%.c=$(BUILD_DIR)/%.o)

DEPS = $(OBJECTS:.o=.d)

.PHONY: all run clean info FORCE

all: $(TARGET)

$(TARGET): $(OBJECTS) FORCE | $(BIN_DIR)
	$(CC) $(CFLAGS) $(OBJECTS) -o $@ $(LDLIBS)

$(BUILD_DIR)/%.o: %.c | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

$(BUILD_DIR):
	mkdir -p "$@"

$(BIN_DIR):
	mkdir -p "$@"

run: all
	./$(TARGET)

info:
	@echo "Compilateur           : $(CC)"
	@echo "Dimension             : $(N)"
	@echo "Optimisation          : $(OPT)"
	@echo "Options               : $(EXTRA)"
	@echo "Chronometrage         : $(CHRONO)"
	@echo "Tests de validation   : $(VALIDATION_SAMPLES)"
	@echo "Graine de validation  : $(VALIDATION_SEED)"
	@echo "Chauffage             : $(WARMUP)"
	@echo "Repetitions           : $(REPETITIONS)"
	@echo "Echantillons          : $(SAMPLES)"
	@echo "Graine du benchmark   : $(SEED)"
	@echo "Configuration         : $(CONFIG_ID)"
	@echo "Repertoire            : $(BUILD_DIR)"

clean:
	rm -rf build bin

-include $(DEPS)

FORCE: