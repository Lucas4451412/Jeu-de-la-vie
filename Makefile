# Make compile d'abord les fichiers .cpp en objets .o, puis lie les objets utiles.
# Toutes les sorties de compilation sont placées sous build.
CXXFLAGS ?= -std=c++17 -Wall -Wextra
SFML_LIBS ?= -lsfml-graphics -lsfml-window -lsfml-system

ifeq ($(OS),Windows_NT)
# Les exécutables Windows portent le suffixe .exe.
EXEEXT := .exe

# Utilise le compilateur livré avec cette installation de SFML 2.6.2.
SFML_INSTALL := C:/Program Files/SFML-2.6.2
# wildcard renvoie le chemin si le fichier existe. La barre inverse protège l'espace du chemin.
ifneq ($(wildcard C:/Program\ Files/SFML-2.6.2/SFML-2.6.2/lib/libsfml-graphics.a),)
SFML_DIR ?= $(SFML_INSTALL)/SFML-2.6.2
endif
ifeq ($(SFML_DIR),$(SFML_INSTALL)/SFML-2.6.2)
# Une valeur de CXX fournie à Make reste prioritaire sur la détection.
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
# cmd.exe utilise le point-virgule pour séparer les répertoires de recherche des DLL.
export PATH := $(if $(MINGW_BIN),$(MINGW_BIN);)$(SFML_DIR)/bin;$(PATH)
endif
else ifneq ($(SFML_DIR),)
# MSYS2 utilise les chemins convertis par cygpath et un deux-points entre les répertoires.
export PATH := $(if $(MINGW_BIN),$(shell cygpath -u "$(MINGW_BIN)"):)$(shell cygpath -u "$(SFML_DIR)/bin"):$(PATH)
endif
endif

ifneq ($(SFML_DIR),)
# Le compilateur cherche les en-têtes avec -I. L'éditeur de liens cherche les bibliothèques avec -L.
SFML_CPPFLAGS := -I"$(SFML_DIR)/include"
SFML_LDFLAGS := -L"$(SFML_DIR)/lib"
endif

BUILD_DIR := build
TARGET := $(BUILD_DIR)/app$(EXEEXT)
# Change chaque chemin source en chemin d'objet, par exemple src/Grille.cpp en build/src/Grille.o.
SOURCES := $(wildcard src/*.cpp Graphique/*.cpp)
OBJECTS := $(patsubst %.cpp,$(BUILD_DIR)/%.o,$(SOURCES))

# Le binaire de test a son propre point d’entrée et réutilise les objets du moteur.
# La liste explicite montre les fichiers nécessaires à la suite en ligne de commande.
TEST_TARGET := $(BUILD_DIR)/test_jeu$(EXEEXT)
TEST_OBJECTS := \
    $(BUILD_DIR)/tests/TestJeu.o \
    $(BUILD_DIR)/src/Cellule.o \
    $(BUILD_DIR)/src/Grille.o \
    $(BUILD_DIR)/src/RegleEvolution.o \
    $(BUILD_DIR)/src/Simulation.o \
    $(BUILD_DIR)/src/LectureFichier.o

# Ces cibles désignent des commandes, même si un fichier porte le même nom.
.PHONY: all run run-console run-graphique test clean
# Si une recette échoue après avoir modifié son fichier cible, Make supprime ce fichier incomplet.
.DELETE_ON_ERROR:

# Première cible ordinaire du fichier, exécutée avec la commande make.
all: $(TARGET)

# Dans une recette, $@ désigne le fichier cible et $^ la liste des dépendances.
$(TARGET): $(OBJECTS)
	$(CXX) $(LDFLAGS) $^ -o "$@" $(SFML_LDFLAGS) $(SFML_LIBS) $(LDLIBS)

$(TEST_TARGET): $(TEST_OBJECTS)
	$(CXX) $(LDFLAGS) $^ -o "$@" $(LDLIBS)

# Les trois règles de compilation produisent des fichiers .d pour suivre les en-têtes inclus.
# Le dossier placé après la barre verticale doit exister avant la compilation de l’objet.
# Le motif % reprend la partie commune du nom de l'objet et du source. $< donne le fichier source.
$(BUILD_DIR)/src/%.o: src/%.cpp Makefile | $(BUILD_DIR)/src
	$(CXX) $(CPPFLAGS) -Iinclude -IGraphique $(CXXFLAGS) -MMD -MP -c "$<" -o "$@"

$(BUILD_DIR)/Graphique/%.o: Graphique/%.cpp Makefile | $(BUILD_DIR)/Graphique
	$(CXX) $(CPPFLAGS) -Iinclude -IGraphique $(SFML_CPPFLAGS) $(CXXFLAGS) -MMD -MP -c "$<" -o "$@"

$(BUILD_DIR)/tests/%.o: tests/%.cpp Makefile | $(BUILD_DIR)/tests
	$(CXX) $(CPPFLAGS) -Iinclude $(CXXFLAGS) -MMD -MP -c "$<" -o "$@"

# Le dossier parent est créé avant ses sous-dossiers, y compris en compilation parallèle.
$(BUILD_DIR)/src $(BUILD_DIR)/Graphique $(BUILD_DIR)/tests: | $(BUILD_DIR)

# Les deux commandes créent le même dossier avec la syntaxe de l'interpréteur.
$(BUILD_DIR) $(BUILD_DIR)/src $(BUILD_DIR)/Graphique $(BUILD_DIR)/tests:
ifeq ($(WINDOWS_CMD),1)
	@if not exist "$(subst /,\,$@)" mkdir "$(subst /,\,$@)"
else
	mkdir -p "$@"
endif

# Les guillemets conservent un chemin avec des espaces dans un seul argument.
ARG_FICHIER :=
ifneq ($(strip $(FICHIER)),)
ARG_FICHIER := "$(FICHIER)"
endif

# La limite facultative passe au lanceur avec --iterations, y compris pour ITERATIONS=0.
ARG_ITERATIONS :=
ifneq ($(strip $(ITERATIONS)),)
ARG_ITERATIONS := --iterations "$(ITERATIONS)"
endif

# Le premier argument du même exécutable sélectionne le mode demandé par la cible.
run: all
	"./$(TARGET)" tous $(ARG_FICHIER) $(ARG_ITERATIONS)

run-console: $(TARGET)
	"./$(TARGET)" console $(ARG_FICHIER) $(ARG_ITERATIONS)

run-graphique: $(TARGET)
	"./$(TARGET)" graphique $(ARG_FICHIER) $(ARG_ITERATIONS)

# Make signale l’échec si le binaire de test termine avec un code de sortie non nul.
test: $(TEST_TARGET)
	"./$(TEST_TARGET)"

# Supprime les objets et les exécutables générés dans le dossier de construction.
clean:
ifeq ($(WINDOWS_CMD),1)
	@if exist "$(BUILD_DIR)" rmdir /s /q "$(BUILD_DIR)"
else
	rm -rf "$(BUILD_DIR)"
endif

# Remplace le suffixe .o par .d dans les deux listes et retire les fichiers en double avec sort.
DEPENDANCES := $(sort $(OBJECTS:.o=.d) $(TEST_OBJECTS:.o=.d))
# Le tiret de -include autorise l'absence des fichiers .d lors de la première compilation.
-include $(DEPENDANCES)
