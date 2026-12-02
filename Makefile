# ==============================================================================
# CONFIGURATION DU COMPILATEUR ET DES DRAPEAUX
# ==============================================================================
CXXFLAGS  ?= -std=c++17 -Wall -Wextra -Wpedantic -O2
SFML_LIBS ?= -lsfml-graphics -lsfml-window -lsfml-system
DEPFLAGS  := -MMD -MP

# ==============================================================================
# COMPATIBILITÉ MULTIPLATEFORME (Linux / WSL vs Windows natif MinGW / MSYS2)
# ==============================================================================
ifeq ($(OS),Windows_NT)
    EXEEXT := .exe
    SFML_INSTALL := C:/Program Files/SFML-2.6.2

    ifneq ($(wildcard C:/Program\ Files/SFML-2.6.2/SFML-2.6.2/lib/libsfml-graphics.a),)
        SFML_DIR ?= $(SFML_INSTALL)/SFML-2.6.2
    endif

    ifeq ($(SFML_DIR),$(SFML_INSTALL)/SFML-2.6.2)
        ifeq ($(origin CXX),default)
            ifneq ($(wildcard C:/Program\ Files/SFML-2.6.2/mingw64/bin/g++.exe),)
                MINGW_BIN := $(SFML_INSTALL)/mingw64/bin
                CXX := "$(MINGW_BIN)/g++.exe"
            endif
        endif
    endif

    ifneq ($(findstring mingw,$(MAKE_HOST)),)
        SHELL := cmd.exe
        WINDOWS_CMD := 1
        ifneq ($(SFML_DIR),)
            export PATH := $(if $(MINGW_BIN),$(MINGW_BIN);)$(SFML_DIR)/bin;$(PATH)
        endif
    else ifneq ($(SFML_DIR),)
        export PATH := $(if $(MINGW_BIN),$(shell cygpath -u "$(MINGW_BIN)"):)$(shell cygpath -u "$(SFML_DIR)/bin"):$(PATH)
    endif
else
    CXX ?= g++
endif

ifneq ($(SFML_DIR),)
    SFML_CPPFLAGS := -I"$(SFML_DIR)/include"
    SFML_LDFLAGS  := -L"$(SFML_DIR)/lib"
endif

# ==============================================================================
# DOSSIERS ET NOMS DES EXÉCUTABLES (Tout isolé dans build/)
# ==============================================================================
SRC_DIR     := src
TEST_DIR    := tests
BUILD_DIR   := build

TARGET      := $(BUILD_DIR)/app$(EXEEXT)
TEST_TARGET := $(BUILD_DIR)/test_jeu$(EXEEXT)

# ==============================================================================
# DÉCOUVERTE AUTOMATIQUE DES SOURCES (Compatible Windows & Linux sans 'find')
# ==============================================================================
# Fonction récursive pure Make pour trouver tous les .cpp dans les sous-dossiers
rwildcard = $(foreach d,$(wildcard $(1:=/*)),$(call rwildcard,$d,$2) $(filter $(subst *,%,$2),$d))

SRCS      := $(call rwildcard,$(SRC_DIR),*.cpp)
CORE_SRCS := $(filter-out $(SRC_DIR)/main.cpp, $(SRCS))
TEST_SRCS := $(call rwildcard,$(TEST_DIR),*.cpp)

# Liste tous les sous-dossiers de src/ et génère les drapeaux -Isrc/noyau -Isrc/moteur ...
SRC_DIRS := $(SRC_DIR) $(sort $(dir $(call rwildcard,$(SRC_DIR),*.h)))
INC_FLAGS := $(addprefix -I,$(SRC_DIRS))

OBJS      := $(patsubst %.cpp,$(BUILD_DIR)/%.o,$(SRCS))
CORE_OBJS := $(patsubst %.cpp,$(BUILD_DIR)/%.o,$(CORE_SRCS))
TEST_OBJS := $(patsubst %.cpp,$(BUILD_DIR)/%.o,$(TEST_SRCS))
DEPS      := $(sort $(OBJS:.o=.d) $(TEST_OBJS:.o=.d))

# ==============================================================================
# RÈGLES PRINCIPALES
# ==============================================================================
.PHONY: all run run-console run-graphique test clean
.DELETE_ON_ERROR:

all: $(TARGET)

# Édition des liens de l'application complète (avec SFML)
$(TARGET): $(OBJS)
	$(CXX) $(LDFLAGS) $^ -o "$@" $(SFML_LDFLAGS) $(SFML_LIBS) $(LDLIBS)

# Édition des liens des tests unitaires (Noyau + Moteur + Persistance, sans SFML)
$(TEST_TARGET): $(CORE_OBJS) $(TEST_OBJS)
	$(CXX) $(LDFLAGS) $^ -o "$@" $(LDLIBS)

# Règle unique de compilation pour tous les .cpp (src/ et tests/)
$(BUILD_DIR)/%.o: %.cpp Makefile
ifeq ($(WINDOWS_CMD),1)
	@if not exist "$(subst /,\,$(dir $@))" mkdir "$(subst /,\,$(dir $@))"
else
	@mkdir -p "$(dir $@)"
endif
	$(CXX) $(CPPFLAGS) $(INC_FLAGS) $(SFML_CPPFLAGS) $(CXXFLAGS) $(DEPFLAGS) -c "$<" -o "$@"

# ==============================================================================
# EXÉCUTION ET TESTS (Arguments CLI conservés)
# ==============================================================================
ARG_FICHIER := $(if $(strip $(FICHIER)),"$(FICHIER)")
ARG_ITERATIONS := $(if $(strip $(ITERATIONS)),--iterations "$(ITERATIONS)")

run: all
	"./$(TARGET)" tous $(ARG_FICHIER) $(ARG_ITERATIONS)

run-console: all
	"./$(TARGET)" console $(ARG_FICHIER) $(ARG_ITERATIONS)

run-graphique: all
	"./$(TARGET)" graphique $(ARG_FICHIER) $(ARG_ITERATIONS)

test: $(TEST_TARGET)
	"./$(TEST_TARGET)"

# ==============================================================================
# NETTOYAGE ET DÉPENDANCES
# ==============================================================================
clean:
ifeq ($(WINDOWS_CMD),1)
	@if exist "$(BUILD_DIR)" rmdir /s /q "$(BUILD_DIR)"
else
	rm -rf "$(BUILD_DIR)"
endif

-include $(DEPS)
