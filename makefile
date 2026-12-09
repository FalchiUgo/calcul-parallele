CC = gcc

# ==========================================
# Configuration generale
# ==========================================

N ?= 2
TYPE ?= int64
OPT ?= -O0
EXTRA ?=
CHRONO ?= 1
REFERENCE ?= hybrid

ALGO ?= all

CSV ?= 1
OUTPUT ?= resultats/performances.csv

VALIDATION_SAMPLES ?= 10
VALIDATION_SEED ?= 42

WARMUP ?= 300
REPETITIONS ?= 1000
SAMPLES ?= 30
SEED ?= 123


# ==========================================
# Selection du type
# ==========================================

ifeq ($(TYPE),int64)

    TYPE_ID = 1
    LIB_REFERENCE = -lflint

else ifeq ($(TYPE),uint64)

    TYPE_ID = 2
    LIB_REFERENCE = -lflint

else ifeq ($(TYPE),float)

    TYPE_ID = 3
    LIB_REFERENCE = -lopenblas

else ifeq ($(TYPE),double)

    TYPE_ID = 4
    LIB_REFERENCE = -lopenblas

else

    $(error TYPE invalide : $(TYPE))

endif


# ==========================================
# Selection de la reference
# ==========================================

ifeq ($(REFERENCE),library)

    REFERENCE_ID = 1

else ifeq ($(REFERENCE),naive)

    REFERENCE_ID = 2

else ifeq ($(REFERENCE),hybrid)

    REFERENCE_ID = 3

else

    $(error REFERENCE invalide : $(REFERENCE))

endif


# ==========================================
# Options de compilation
# ==========================================

CFLAGS = -std=c99 -Wall -Wextra -pedantic $(OPT) $(EXTRA)

CPPFLAGS = -DMAT_DIM=$(N) \
           -DSCALAR_TYPE=$(TYPE_ID) \
           -DREFERENCE_MODE=$(REFERENCE_ID) \
           -DVALIDATION_SAMPLES=$(VALIDATION_SAMPLES) \
           -DVALIDATION_SEED=$(VALIDATION_SEED) \
           -DBENCH_WARMUP=$(WARMUP) \
           -DBENCH_REPETITIONS=$(REPETITIONS) \
           -DBENCH_SAMPLES=$(SAMPLES) \
           -DBENCH_SEED=$(SEED) \
           -DCHRONO_MODE=$(CHRONO) \
           -DALGO_SELECTION='"$(ALGO)"' \
           -DNOM_COMPILATEUR='"$(CC)"' \
           -DNOM_OPTIMISATION='"$(OPT)"' \
           -DOPTIONS_SUPPLEMENTAIRES='"$(EXTRA)"' \
           -DCSV_ENABLED=$(CSV) \
           -DCSV_PATH='"$(OUTPUT)"'

LDLIBS = $(LIB_REFERENCE) -lm


# ==========================================
# Identification de la configuration
# ==========================================

CONFIG_ID := $(shell printf '%s\n' '$(CC)' '$(CFLAGS)' '$(CPPFLAGS)' '$(LDLIBS)' | sha256sum | cut -c1-16)

CPPFLAGS += -DIDENTIFIANT_CONFIG='"$(CONFIG_ID)"'


# ==========================================
# Repertoires
# ==========================================

BUILD_DIR = build/$(TYPE)_N$(N)_$(CONFIG_ID)

BIN_DIR = bin

TARGET = $(BIN_DIR)/test_calcul


# ==========================================
# Sources
# ==========================================

SOURCES = main.c \
          algorithmes.c \
          utilitaires.c \
          reference.c \
          reference_benchmark.c \
          validation.c \
          benchmark.c \
          donnees.c \
          catalogue.c \
          resultats.c

OBJECTS = $(SOURCES:%.c=$(BUILD_DIR)/%.o)

DEPS = $(OBJECTS:.o=.d)


# ==========================================
# Compilation
# ==========================================

.PHONY: all run list clean info FORCE

all: $(TARGET)

$(TARGET): $(OBJECTS) FORCE | $(BIN_DIR)
	$(CC) $(CFLAGS) $(OBJECTS) -o $@ $(LDLIBS)

$(BUILD_DIR)/utilitaires.o: utilitaires.c | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -fno-fast-math -MMD -MP -c $< -o $@

$(BUILD_DIR)/%.o: %.c | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

$(BUILD_DIR):
	mkdir -p "$@"

$(BIN_DIR):
	mkdir -p "$@"


# ==========================================
# Execution
# ==========================================

run: all
	mkdir -p "$(dir $(OUTPUT))"
	OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=1 ./$(TARGET)

list: all
	OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=1 ./$(TARGET) --list


# ==========================================
# Informations
# ==========================================

info:
	@echo "Compilateur          : $(CC)"
	@echo "Dimension            : $(N)"
	@echo "Type                 : $(TYPE)"
	@echo "Optimisation         : $(OPT)"
	@echo "Options              : $(EXTRA)"
	@echo "Algorithmes          : $(ALGO)"
	@echo "Reference            : $(REFERENCE)"
	@echo "Chronometrage        : $(CHRONO)"
	@echo "Validation           : $(VALIDATION_SAMPLES)"
	@echo "Graine validation    : $(VALIDATION_SEED)"
	@echo "Chauffage            : $(WARMUP)"
	@echo "Repetitions          : $(REPETITIONS)"
	@echo "Echantillons         : $(SAMPLES)"
	@echo "Graine benchmark     : $(SEED)"
	@echo "Export CSV           : $(CSV)"
	@echo "Fichier CSV          : $(OUTPUT)"
	@echo "Bibliotheque         : $(LIB_REFERENCE)"
	@echo "Configuration        : $(CONFIG_ID)"
	@echo "Repertoire           : $(BUILD_DIR)"


# ==========================================
# Nettoyage
# ==========================================

clean:
	rm -rf build bin

-include $(DEPS)

FORCE: