CC = gcc

# =========================================================
# 1. PARAMETRES
# =========================================================

N ?= 2
TYPE ?= int64

OPT ?= -O0
EXTRA ?=

AVX512 ?= 0
SCALAR_FLAGS ?=
AVX512_FLAGS ?= -mavx512f -mavx512dq

OPENMP_SIMD ?= 0

OPENMP_FLAGS ?= -fopenmp-simd -mavx512f -mavx512dq -mprefer-vector-width=512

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


# =========================================================
# 2. TYPES NUMERIQUES
# =========================================================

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
    $(error Type numerique inconnu : $(TYPE))
endif


# =========================================================
# 3. MODE DE REFERENCE
# =========================================================

ifeq ($(REFERENCE),library)
    REFERENCE_ID = 1
else ifeq ($(REFERENCE),naive)
    REFERENCE_ID = 2
else ifeq ($(REFERENCE),hybrid)
    REFERENCE_ID = 3
else
    $(error Mode de reference inconnu : $(REFERENCE))
endif


# =========================================================
# 4. OPTIONS DE COMPILATION
# =========================================================

CFLAGS = -std=c99 -Wall -Wextra -pedantic $(OPT) $(EXTRA)

OPTIONS_DESCRIPTION = $(EXTRA) \
    scalar=$(SCALAR_FLAGS) \
    avx512=$(AVX512) \
    avx512_flags=$(AVX512_FLAGS) \
    openmp=$(OPENMP_SIMD) \
    openmp_flags=$(OPENMP_FLAGS)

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
           -DENABLE_AVX512=$(AVX512) \
           -DALGO_SELECTION='"$(ALGO)"' \
           -DNOM_COMPILATEUR='"$(CC)"' \
           -DNOM_OPTIMISATION='"$(OPT)"' \
           -DOPTIONS_SUPPLEMENTAIRES='"$(OPTIONS_DESCRIPTION)"' \
           -DCSV_ENABLED=$(CSV) \
           -DENABLE_OPENMP_SIMD=$(OPENMP_SIMD) \
           -DCSV_PATH='"$(OUTPUT)"'

LDLIBS = $(LIB_REFERENCE) -lm


# =========================================================
# 5. IDENTIFIANT DE CONFIGURATION
# =========================================================

CONFIG_ID := $(shell printf '%s\n' \
    "$(CC)" "$(CFLAGS)" "$(N)" "$(TYPE)" \
    "$(REFERENCE)" "$(CHRONO)" "$(ALGO)" \
    "$(CSV)" "$(OUTPUT)" \
    "$(VALIDATION_SAMPLES)" "$(VALIDATION_SEED)" \
    "$(WARMUP)" "$(REPETITIONS)" "$(SAMPLES)" "$(SEED)" \
    "$(LDLIBS)" "$(AVX512)" \
    "$(SCALAR_FLAGS)" "$(AVX512_FLAGS)" \
    "$(OPENMP_SIMD)" "$(OPENMP_FLAGS)" \
    | sha256sum | cut -c1-16)

CPPFLAGS += -DIDENTIFIANT_CONFIG='"$(CONFIG_ID)"'


# =========================================================
# 6. FICHIERS
# =========================================================

BUILD_DIR = build/$(TYPE)_N$(N)_$(CONFIG_ID)
BIN_DIR = bin
TARGET = $(BIN_DIR)/test_calcul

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

ifeq ($(AVX512),1)
    SOURCES += simd_avx512.c
endif
ifeq ($(OPENMP_SIMD),1)
    SOURCES += simd_openmp.c
endif

OBJECTS = $(SOURCES:%.c=$(BUILD_DIR)/%.o)
DEPS = $(OBJECTS:.o=.d)


# =========================================================
# 7. COMPILATION
# =========================================================

.PHONY: all run list clean info FORCE

all: $(TARGET)

$(TARGET): $(OBJECTS) FORCE | $(BIN_DIR)
	$(CC) $(CFLAGS) $(OBJECTS) -o $@ $(LDLIBS)


# Algorithmes classiques

$(BUILD_DIR)/algorithmes.o: algorithmes.c | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SCALAR_FLAGS) -MMD -MP -c $< -o $@


# Algorithmes AVX-512

$(BUILD_DIR)/simd_avx512.o: simd_avx512.c | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(AVX512_FLAGS) -MMD -MP -c $< -o $@

# Algorithmes OPENMP
$(BUILD_DIR)/simd_openmp.o: simd_openmp.c | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(OPENMP_FLAGS) -MMD -MP -c $< -o $@


# Comparaison numerique sans fast-math

$(BUILD_DIR)/utilitaires.o: utilitaires.c | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -fno-fast-math -MMD -MP -c $< -o $@


# Autres modules

$(BUILD_DIR)/%.o: %.c | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@


$(BUILD_DIR):
	mkdir -p "$@"

$(BIN_DIR):
	mkdir -p "$@"


# =========================================================
# 8. EXECUTION
# =========================================================

run: all
	mkdir -p "$(dir $(OUTPUT))"
	OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=1 ./$(TARGET)

list: all
	OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=1 ./$(TARGET) --list


# =========================================================
# 9. INFORMATIONS
# =========================================================

info:
	@echo "Configuration : $(CONFIG_ID)"
	@echo "Compilateur   : $(CC)"
	@echo "Dimension     : $(N)"
	@echo "Type          : $(TYPE)"
	@echo "Optimisation  : $(OPT)"
	@echo "Extra         : $(EXTRA)"
	@echo "Scalaire      : $(SCALAR_FLAGS)"
	@echo "AVX512        : $(AVX512)"
	@echo "Options AVX   : $(AVX512_FLAGS)"
    @echo "OpenMP SIMD   : $(OPENMP_SIMD)"
	@echo "Options OMP   : $(OPENMP_FLAGS)"
	@echo "Reference     : $(REFERENCE)"
	@echo "Algorithme    : $(ALGO)"
	@echo "Chronometrage : $(CHRONO)"
	@echo "Chauffage     : $(WARMUP)"
	@echo "Repetitions   : $(REPETITIONS)"
	@echo "Echantillons  : $(SAMPLES)"
	@echo "Graine        : $(SEED)"
	@echo "Sortie        : $(OUTPUT)"


# =========================================================
# 10. NETTOYAGE ET DEPENDANCES
# =========================================================

clean:
	rm -rf build bin

-include $(DEPS)

FORCE:


# ============================================================
# CAMPAGNES EXPERIMENTALES
# ============================================================

DIMENSIONS ?= 32 64 128
TYPES ?= int64 uint64 float double
PROFILS ?= O0 O1 O2 O3 Ofast unroll novec native
OPERATIONS ?= mv vm mm

SELECTION ?= principal

.PHONY: campagne

campagne:
	@set -e; \
	for dim in $(DIMENSIONS); do \
	    for profil in $(PROFILS); do \
	        for type in $(TYPES); do \
	            opt=""; \
	            extra=""; \
	            scalar=""; \
	            case "$$profil" in \
	                O0) opt="-O0" ;; \
	                O1) opt="-O1" ;; \
	                O2) opt="-O2" ;; \
	                O3) opt="-O3" ;; \
	                Ofast) opt="-Ofast" ;; \
	                unroll) \
	                    opt="-O3"; \
	                    extra="-funroll-all-loops" ;; \
	                novec) \
	                    opt="-O3"; \
	                    scalar="-fno-tree-vectorize" ;; \
	                native) \
	                    opt="-O3"; \
	                    extra="-march=native" ;; \
	                *) \
	                    echo "Profil inconnu : $$profil"; \
	                    exit 1 ;; \
	            esac; \
	            for operation in $(OPERATIONS); do \
	                selection="$$operation"; \
	                if [ "$(SELECTION)" = "principal" ]; then \
	                    selection="$${operation}_principal"; \
	                fi; \
	                echo ""; \
	                echo "======================================"; \
	                echo "DATE        : $$(date)"; \
	                echo "TYPE        : $$type"; \
	                echo "DIMENSION   : $$dim"; \
	                echo "PROFIL      : $$profil"; \
	                echo "SELECTION   : $$selection"; \
	                echo "CHAUFFAGES  : $(WARMUP)"; \
	                echo "REPETITIONS : $(REPETITIONS)"; \
	                echo "======================================"; \
	                time $(MAKE) run \
	                    TYPE=$$type \
	                    N=$$dim \
	                    OPT="$$opt" \
	                    EXTRA="$$extra" \
	                    SCALAR_FLAGS="$$scalar" \
	                    ALGO="$$selection"; \
	            done; \
	        done; \
	    done; \
	done