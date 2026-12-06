# Jeu de la vie

Implémentation modulaire du Jeu de la Vie de Conway en C++17. Le projet sépare la logique métier, les règles d'évolution, la persistance, les cas d'utilisation et les interfaces. Les règles, les états de cellules, les sources de grille et les modes d'affichage peuvent être combinés ou remplacés via une architecture basée sur des interfaces et des fabriques.

<!-- Placeholder : ajouter une capture GIF de l'interface console ici. -->
<!-- Placeholder : ajouter une capture PNG/GIF de l'interface SFML ici. -->

## Fonctionnalités principales

- Deux interfaces : affichage terminal avec couleurs ANSI et interface graphique plein écran SFML.
- Trois règles disponibles : Conway (`B3/S23`), HighLife (`B36/S23`) et Day & Night (`B3678/S34678`).
- Grilles chargées depuis un fichier, générées aléatoirement ou créées vides pour édition.
- Cellules vivantes, mortes et obstacles vivants ou morts.
- Modes de grille borné et torique.
- Mode interactif de configuration console avec presets sauvegardés dans `presets/`.
- Interface graphique avec pause, pas à pas, redémarrage, changement de topologie et insertion de motifs.
- Sauvegarde automatique des générations dans `out/<horodatage>_<mode>/` sous forme de fichiers de grille.
- Tests unitaires intégrés couvrant les cellules, grilles, règles, motifs, simulations, fichiers et sauvegardes.

## Architecture du projet

```text
.
├── Makefile
├── jeu-de-la-vie.bat
├── src/
│   ├── Main.cpp
│   ├── business/          # Cellule, Grille, Motif
│   ├── services/          # Règles d'évolution et génération de grilles
│   ├── persistance/       # Lecture/écriture, sorties des générations, presets
│   ├── use_case/          # Simulation, lancement, interfaces abstraites
│   └── front/
│       ├── console/       # Menu et affichage terminal
│       └── sfml/          # Fenêtre, vue de grille et panneau de commandes
├── grilles/               # Grilles textuelles fournies
├── assets/                # Police utilisée par l'interface SFML
├── tests/                 # Programme de tests unitaires
├── diagrams/              # Diagrammes UML Mermaid et images
├── build/                 # Objet, dépendances et exécutables générés
└── release/               # Package distribué sous Windows
```

- `business` représente les données et les opérations centrales du jeu.
- `services` contient les règles et les stratégies de création de grille.
- `use_case` orchestre une simulation sans dépendre directement d'une implémentation graphique particulière.
- `front` fournit les implémentations console et SFML derrière les interfaces communes.
- `persistance` gère les fichiers de grille, les snapshots de générations et les configurations enregistrées.

## Installation et exécution

### Option 1 : Utilisation rapide via la Release (Windows)

1. Télécharger l'archive `.zip` depuis l'onglet **Releases** du dépôt.
2. Extraire l'archive dans un dossier local.
3. Double-cliquer sur `jeu-de-la-vie.bat`.

L'archive contient l'exécutable, les DLL Windows nécessaires à SFML, les polices et les grilles préinstallées.

### Option 2 : Compilation depuis les sources

**Prérequis**

- Compilateur C++ compatible C++17.
- `make`.
- SFML **2.6.2**.
- Sur Windows natif, la configuration du Makefile attend SFML dans `C:/Program Files/SFML-2.6.2/SFML-2.6.2` et le compilateur MinGW associé dans `C:/Program Files/SFML-2.6.2/mingw64/bin`.

```bash
git clone <URL_DU_DEPOT>
cd Jeu-de-la-vie
make
```

L'option Windows peut être surchargée avec `SFML_DIR` si nécessaire. Sur Linux/WSL, `g++` est utilisé par défaut lorsque `CXX` n'est pas défini.

**Après compilation, deux méthodes sont disponibles :**

1. Compiler puis lancer depuis la racine avec le script Windows :

```bat
make
jeu-de-la-vie.bat
```

2. Compiler et lancer directement avec `make run`. Le Makefile transmet les variables `FICHIER` et `ITERATIONS` :

```bash
make run
make run FICHIER="grilles/glider.txt" ITERATIONS=200
make run-console FICHIER="grilles/pulsar.txt" ITERATIONS=100
make run-graphique FICHIER="grilles/glider.txt" ITERATIONS=300
```

- `make run` lance le mode `tous` : graphique puis console.
- `make run-console` lance uniquement l'affichage terminal.
- `make run-graphique` lance uniquement l'affichage SFML.

## Utilisation et arguments CLI

Sans argument en ligne de commande, `build/app.exe` ouvre le menu console de configuration. La commande `jeu-de-la-vie.bat` sans argument utilise également ce comportement.

Format direct :

```text
app [graphique|console|tous] [SOURCE] [OPTIONS]
app --help
app -h
```

Le premier argument après le nom du programme sélectionne le mode. Les options suivantes sont acceptées dans un ordre indifférent.

### Sources de grille

- `<fichier>` : charge un fichier texte de grille.
- `--random <largeur> <hauteur> [densite]` : crée une grille aléatoire. La densité doit être comprise entre `0.0` et `1.0` ; elle vaut `0.3` par défaut.
- `--vide <largeur> <hauteur>` : crée une grille sans cellules vivantes, adaptée à l'édition graphique.

Une seule source peut être fournie. Sans source en ligne de commande, l'exécutable utilise `grilles/pulsar.txt`.

### Options

- `--regle conway|highlife|daynight` : sélectionne la règle d'évolution.
- `--iterations <N>` : limite le nombre de générations. `N` doit être un entier positif ou nul ; la limite vaut `500` par défaut.
- `--torique` : relie les bords opposés de la grille.
- `--no-save` : désactive les fichiers de génération sous `out/`.
- `--menu` : ouvre le menu console avant le lancement.

### Format des fichiers de grille

La première ligne contient la hauteur puis la largeur :

```text
<hauteur> <largeur>
<hauteur lignes de <largeur> valeurs>
```

Les valeurs sont séparées par des espaces :

| Valeur | État |
|---|---|
| `0` | cellule morte |
| `1` | cellule vivante |
| `2` | obstacle mort |
| `3` | obstacle vivant |

Exemple minimal d'un blinker :

```text
3 3
0 0 0
1 1 1
0 0 0
```

À la sauvegarde, les fichiers sont écrits au format ci-dessus. Ils sont placés dans `out/<horodatage>_<mode>/` et nommés `gen_0000.txt`, `gen_0001.txt`, etc.

### Exemples

```bash
make run FICHIER="grilles/glider.txt" ITERATIONS=100

./build/app.exe console grilles/pulsar.txt --iterations 200 --torique --no-save

./build/app.exe graphique --random 40 25 0.35 --regle highlife --iterations 300

./build/app.exe tous --vide 20 20 --regle daynight --iterations 500 --menu
```

Sous Windows CMD, utiliser `build\app.exe` plutôt que `./build/app.exe`.

### Interface graphique

- `Flèche haut` / `Flèche bas` : augmente ou réduit la vitesse.
- `Espace` : pause / reprise.
- `N` : avance d'une génération en pause.
- `R` : restaure la grille initiale.
- `T` : bascule le voisinage torique.
- Clic gauche : bascule une cellule entre vivante et morte.
- Clic droit : fige ou libère une cellule.
- `1`, `2`, `3` : place respectivement un planeur, un clignotant ou un bloc à la position du pointeur.
- `Échap` : ferme la fenêtre.

### Tests

```bash
make test
```

Cette cible compile `build/test_jeu.exe` sur Windows ou `build/test_jeu` sur Linux/WSL, puis exécute les tests.

## Licence

Le projet est distribué sous licence MIT. Le texte complet est disponible dans [LICENSE](LICENSE).

La police **Tuffy 1.1** utilisée par l'interface SFML est placée dans le domaine public. Cette copie provient des ressources des exemples de SFML 2.6.2. Les conditions de cette police sont conservées dans [assets/Licence-Tuffy.txt](assets/Licence-Tuffy.txt).
