CXXFLAGS ?= -std=c++17 -Wall -Wextra
THREAD_FLAGS ?= -pthread
SFML_LIBS ?= -lsfml-graphics -lsfml-window -lsfml-system

ifeq ($(OS),Windows_NT)
EXEEXT := .exe

# Utilise le compilateur livré avec cette installation de SFML 2.6.2.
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

# Sélectionne cmd.exe pour le Make natif de MinGW, et sh pour le Make de MSYS2.
ifneq ($(findstring mingw,$(MAKE_HOST)),)
SHELL := cmd.exe
WINDOWS_CMD := 1
ifneq ($(SFML_DIR),)
export PATH := $(if $(MINGW_BIN),$(MINGW_BIN);)$(SFML_DIR)/bin;$(PATH)
endif
else ifneq ($(SFML_DIR),)
export PATH := $(if $(MINGW_BIN),$(shell cygpath -u "$(MINGW_BIN)"):)$(shell cygpath -u "$(SFML_DIR)/bin"):$(PATH)
endif
endif

ifneq ($(SFML_DIR),)
SFML_CPPFLAGS := -I"$(SFML_DIR)/include"
SFML_LDFLAGS := -L"$(SFML_DIR)/lib"
endif

BUILD_DIR := build
TARGET := $(BUILD_DIR)/app$(EXEEXT)
SOURCES := $(wildcard src/*.cpp Graphique/*.cpp)
OBJECTS := $(patsubst %.cpp,$(BUILD_DIR)/%.o,$(SOURCES))
TEST_TARGET := $(BUILD_DIR)/test_jeu$(EXEEXT)
TEST_OBJECTS := $(BUILD_DIR)/tests/test_jeu.o $(addprefix $(BUILD_DIR)/src/,Cellule.o Grille.o RegleEvolution.o Simulation.o lecture_fichier.o)

.PHONY: all run run-console run-graphique test clean
.DELETE_ON_ERROR:

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(LDFLAGS) $^ -o "$@" $(SFML_LDFLAGS) $(SFML_LIBS) $(THREAD_FLAGS) $(LDLIBS)

$(TEST_TARGET): $(TEST_OBJECTS)
	$(CXX) $(LDFLAGS) $^ -o "$@" $(THREAD_FLAGS) $(LDLIBS)

$(BUILD_DIR)/src/%.o: src/%.cpp Makefile | $(BUILD_DIR)/src
	$(CXX) $(CPPFLAGS) -Iinclude -IGraphique $(CXXFLAGS) $(THREAD_FLAGS) -MMD -MP -c "$<" -o "$@"

$(BUILD_DIR)/Graphique/%.o: Graphique/%.cpp Makefile | $(BUILD_DIR)/Graphique
	$(CXX) $(CPPFLAGS) -Iinclude -IGraphique $(SFML_CPPFLAGS) $(CXXFLAGS) -MMD -MP -c "$<" -o "$@"

$(BUILD_DIR)/tests/%.o: tests/%.cpp Makefile | $(BUILD_DIR)/tests
	$(CXX) $(CPPFLAGS) -Iinclude $(CXXFLAGS) $(THREAD_FLAGS) -MMD -MP -c "$<" -o "$@"

$(BUILD_DIR)/src $(BUILD_DIR)/Graphique $(BUILD_DIR)/tests: | $(BUILD_DIR)

$(BUILD_DIR) $(BUILD_DIR)/src $(BUILD_DIR)/Graphique $(BUILD_DIR)/tests:
ifeq ($(WINDOWS_CMD),1)
	@if not exist "$(subst /,\,$@)" mkdir "$(subst /,\,$@)"
else
	mkdir -p "$@"
endif

ARG_FICHIER := $(if $(strip $(FICHIER)),"$(FICHIER)")
ARG_ITERATIONS := $(if $(strip $(ITERATIONS)),--iterations "$(ITERATIONS)")

run: all
	"./$(TARGET)" tous $(ARG_FICHIER) $(ARG_ITERATIONS)

run-console: $(TARGET)
	"./$(TARGET)" console $(ARG_FICHIER) $(ARG_ITERATIONS)

run-graphique: $(TARGET)
	"./$(TARGET)" graphique $(ARG_FICHIER) $(ARG_ITERATIONS)

test: $(TEST_TARGET)
	"./$(TEST_TARGET)"

clean:
ifeq ($(WINDOWS_CMD),1)
	@if exist "$(BUILD_DIR)" rmdir /s /q "$(BUILD_DIR)"
else
	rm -rf "$(BUILD_DIR)"
endif

-include $(patsubst %.o,%.d,$(sort $(OBJECTS) $(TEST_OBJECTS)))
