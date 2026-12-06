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
    SFML_DIR     ?= $(SFML_INSTALL)/SFML-2.6.2
    MINGW_BIN    := $(SFML_INSTALL)/mingw64/bin

    ifeq ($(origin CXX),default)
        CXX := "$(MINGW_BIN)/g++.exe"
    endif

    # Détecte si on est sous MSYS2/Git Bash (MSYSTEM défini) ou sous Windows CMD natif
    ifdef MSYSTEM
        export PATH := $(shell cygpath -u "$(MINGW_BIN)"):$(shell cygpath -u "$(SFML_DIR)/bin"):$(PATH)
    else
        SHELL := cmd.exe
        WINDOWS_CMD := 1
        export PATH := $(MINGW_BIN);$(SFML_DIR)/bin;$(PATH)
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
CORE_SRCS := $(filter-out $(SRC_DIR)/Main.cpp $(SRC_DIR)/front/sfml/%, $(SRCS))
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

# ==============================================================================
# CRÉATION DU PACKAGE DE DISTRIBUTION (RELEASE WINDOWS)
# ==============================================================================
RELEASE_DIR := release

release: all
ifeq ($(WINDOWS_CMD),1)
	@if exist "$(RELEASE_DIR)" rmdir /s /q "$(RELEASE_DIR)"
	@mkdir "$(RELEASE_DIR)\build"
	@copy /Y "$(subst /,\,$(TARGET))" "$(RELEASE_DIR)\build\" >nul
	@copy /Y "$(subst /,\,$(SFML_DIR))\bin\sfml-graphics-2.dll" "$(RELEASE_DIR)\build\" >nul
	@copy /Y "$(subst /,\,$(SFML_DIR))\bin\sfml-window-2.dll" "$(RELEASE_DIR)\build\" >nul
	@copy /Y "$(subst /,\,$(SFML_DIR))\bin\sfml-system-2.dll" "$(RELEASE_DIR)\build\" >nul
	@copy /Y "$(subst /,\,$(MINGW_BIN))\libgcc_s_seh-1.dll" "$(RELEASE_DIR)\build\" >nul
	@copy /Y "$(subst /,\,$(MINGW_BIN))\libstdc++-6.dll" "$(RELEASE_DIR)\build\" >nul
	@copy /Y "$(subst /,\,$(MINGW_BIN))\libwinpthread-1.dll" "$(RELEASE_DIR)\build\" >nul
	@copy /Y "jeu-de-la-vie.bat" "$(RELEASE_DIR)\" >nul
	@if exist "assets" xcopy /E /I /Y "assets" "$(RELEASE_DIR)\assets\" >nul
	@if exist "grilles" xcopy /E /I /Y "grilles" "$(RELEASE_DIR)\grilles\" >nul
	@echo Package pret dans le dossier $(RELEASE_DIR)\ 
else
	@echo La cible 'release' est configuree pour Windows CMD.
endif