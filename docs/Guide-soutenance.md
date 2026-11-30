# Guide de soutenance du Jeu de la vie

Le programme fait évoluer une grille de cellules en C++17. À chaque génération, il applique la règle de Conway aux états observés à la génération précédente. Les modes console et graphique partagent le même modèle de simulation. SFML intervient dans la fenêtre, les événements et le dessin.

Les ajouts de la refonte sont expliqués avec leurs numéros de ligne. [Lecture annotée du code](Lecture-du-code.md)

![Interface graphique du Jeu de la vie](interface.png)

## Correspondance avec l’énoncé

| Exigence de Projet.html | Emplacement et comportement |
| --- | --- |
| Grille rectangulaire lue depuis un fichier passé en paramètre | Le fichier commence par la hauteur et la largeur, suivies des états 0 et 1. `FICHIER` transmet le chemin au programme. |
| Règles de Conway et évolution synchrone | `RegleConway` décide de la vie d’une cellule. `Grille` calcule toute la génération avant de l’appliquer. |
| Arrêt sur une grille stable ou à la limite | `Simulation` comptabilise les générations et signale le motif de l’arrêt. La limite vaut 50 par défaut. |
| C++ orienté objet et interface SFML | Les classes du modèle calculent et conservent les données. Les classes graphiques lisent ces données et traitent les actions de l’utilisateur. |
| Démarrage automatique et délai réglable | L’horloge graphique démarre au lancement. Les flèches modifient le délai en cours d’exécution. |
| Test paramétré par l’état attendu et le nombre d’itérations | `make test` exécute notamment `verifierEvolution` avec des résultats attendus écrits à la main. |
| Diagrammes de classes, d’activité et de séquence | Les fichiers rendus et les sources modifiables sont dans [docs/uml](uml/). |
| Export des générations console dans `<nom_du_fichier_dentree>_out` | Livrable attribué à l’autre membre du groupe. L’appel actuel à `ecrireGrille` utilise le chemin d’entrée. Utiliser une copie de la grille pour toute démonstration du mode console. |

Les quatre extensions du sujet sont disponibles. Le tore et les obstacles agissent sur le modèle. Le planeur, le clignotant et le bloc sont insérables au clavier pendant la session graphique. Le calcul des générations peut être distribué entre plusieurs tâches. L’utilisation de Git par les deux membres fait partie de l’organisation du travail de groupe.

## Lancer et démontrer

```powershell
make all
make test
make run-graphique "FICHIER=Grille/grille.txt" ITERATIONS=120
```

`FICHIER` et `ITERATIONS` sont facultatifs. Le programme utilise `Grille/grille.txt` et 50 générations par défaut. `make run` démarre le graphique, attend la fermeture de la fenêtre, puis lance une deuxième simulation en console à partir du fichier. Une limite de zéro affiche la grille de départ dès le lancement.

| Commande graphique | Effet |
| --- | --- |
| ↑ | Retire 50 ms au délai par génération, avec un minimum de 50 ms. |
| ↓ | Ajoute 50 ms au délai, avec un maximum de 2 000 ms. |
| Espace | Met en pause ou reprend une simulation en cours. |
| N | Calcule une seule génération en pause. |
| R | Restaure la grille chargée et remet le compteur à zéro. Le redémarrage utilise la topologie et le délai courants. |
| T | Bascule entre les bords classiques et la grille torique. |
| Clic gauche | Bascule une case modifiable entre vivante et morte. |
| Clic droit | Fige ou libère la case en conservant son état actuel. |
| 1, 2, 3 | Insère un planeur, un clignotant ou un bloc. Le pointeur désigne le coin supérieur gauche du motif. |

Une grille stable ou à la limite reste affichée. La croix ferme la fenêtre. Une modification de la grille ou de la topologie peut réactiver une grille stable s’il reste des générations disponibles. À la limite, la commande `R` démarre un nouveau calcul.

## Architecture orientée objet

| Élément | Responsabilité |
| --- | --- |
| `main` | Crée le lanceur et retourne le code de sortie du programme. |
| `LancerJeu` | Lit les options, construit le modèle et lance le mode choisi. |
| `Simulation` | Possède la grille de référence et la grille courante. Gère le numéro de génération, la limite, l’arrêt, le redémarrage et les modifications. |
| `Grille` | Stocke les cellules, connaît leurs voisines et calcule un pas d’évolution. |
| `Cellule` et `EtatCellule` | Représentent l’état d’une case et sa propriété d’obstacle. |
| `RegleEvolution` et `RegleConway` | Séparent le contrat d’une règle et la règle concrète de Conway. |
| `Graphique` | Pilote la fenêtre SFML et traduit les événements en commandes. |
| `VueGrille` et `PanneauCommandes` | Dessinent le plateau et l’aide à l’écran. |

### Les en-têtes et le point d’entrée

```cpp
#include "Lancement_mode.h"

int main(int argc, char* argv[]) {
    LancerJeu jeu;
    return jeu.executer(argc, argv);
}
```

La première ligne donne au compilateur la déclaration de `LancerJeu`. `argc` compte les arguments du terminal, avec le nom du programme en première position. `argv` donne accès aux chaînes correspondantes. La déclaration `LancerJeu jeu` construit le lanceur. L’appel `executer` transmet les arguments et son résultat devient le code de sortie. Le résultat vaut zéro après un lancement réussi et un en cas d’erreur traitée. [main.cpp](../src/main.cpp)

Les classes déclarent leurs méthodes dans les fichiers `.h`. Les fichiers `.cpp` contiennent les corps, identifiés par le préfixe `NomDeClasse::`. Dans `PanneauCommandes`, les méthodes privées `dessinerTexte`, `dessinerRaccourci` et `dessinerLegende` cachent les détails du rendu aux appelants. Le point d’entrée graphique s’appuie sur les opérations publiques `dessiner` et `estDisponible`. [Panneau_commandes.h](../Graphique/Panneau_commandes.h)

### Les principes SOLID dans ce projet

- **Responsabilité unique.** Le dessin du panneau peut changer dans `PanneauCommandes`. Les règles de naissance et de survie se vérifient dans `RegleConway`. Les conditions d’arrêt de la simulation sont dans `Simulation`.
- **Ouverture aux extensions.** Une autre règle peut hériter de `RegleEvolution` et redéfinir `determinerEtatSuivant`. Le constructeur de la simulation reçoit l’objet règle choisi par le lanceur.
- **Substitution.** Les méthodes virtuelles exposent un contrat commun. `Cellule` interroge `estVivante` aussi bien sur un `EtatVivante` que sur un `EtatMorte`. La grille interroge les règles avec les mêmes entrées, l’état actuel et le nombre de voisines.
- **Ségrégation des interfaces.** Le contrat d’une règle se résume au calcul d’un état suivant. `Simulation::grille()` expose la grille par une référence constante pour que l’affichage puisse lire les états. Les commandes de modification passent par des méthodes dédiées.
- **Inversion des dépendances.** `Simulation` et `Grille` reçoivent une `RegleEvolution` par référence constante. Le choix de `RegleConway` est fait dans le lanceur.

## Lecture du lancement et de la simulation

### Les options et la création des objets

`LancerJeu::lireOptions` commence par les options par défaut. Le premier argument, s’il est présent, indique le mode ou demande l’aide. Les suivants fournissent le chemin et `--iterations N`. `std::from_chars` tente de convertir la chaîne en entier. `resultat.ec` signale une erreur de conversion. Le pointeur `resultat.ptr` doit atteindre la fin de la chaîne pour que `12abc` soit refusé. Le test `options.limite < 0` écarte les limites négatives. `executer` intercepte les exceptions et écrit le message d’erreur dans `std::cerr`. [Lancement_mode.cpp](../src/Lancement_mode.cpp)

Dans `lancerGraphique`, `lireGrille` construit la grille à partir de la matrice du fichier. `regle` est ensuite construite avant `simulation`. La simulation garde une référence vers `regle`, qui reste donc valide pendant toute l’ouverture de la fenêtre. `std::move(grille)` transfère la grille au constructeur. La simulation copie ce contenu dans `grilleInitiale` puis déplace la grille reçue vers `grilleCourante`. La première sert au redémarrage et la seconde au calcul. [Lancement_mode.cpp](../src/Lancement_mode.cpp) · [Simulation.cpp](../src/Simulation.cpp)

### Le calcul d’une génération et les conditions d’arrêt

```cpp
void Simulation::avancer() {
    if (etatCourant != Etat::EnCours) {
        return;
    }

    const bool aChange = grilleCourante.evoluer(regle, nombreTravailleurs);
    ++nombreGenerations;
    if (!aChange) {
        etatCourant = Etat::Stable;
        return;
    }
    reactiverSiPossible();
}
```

1. Le premier `if` protège les états de fin. Un nouvel appel à `avancer` après l’arrêt laisse le compteur intact.
2. `evoluer` applique un pas et indique si au moins une cellule a changé.
3. `++nombreGenerations` comptabilise le pas effectué, y compris le pas qui a permis de constater la stabilité.
4. Une absence de changement établit que deux générations consécutives sont identiques. L’état `Stable` est retenu.
5. Si la grille a changé, `reactiverSiPossible` compare le compteur à la limite. L’état suivant est `EnCours` ou `LimiteAtteinte`.

Un bloc de quatre cellules en carré est stable. Un clignotant repasse dans sa position initiale après deux générations. Chacune de ses générations étant différente de la précédente, il poursuit son évolution jusqu’à la limite. `redemarrer` recopie la grille initiale, lui applique la topologie courante, remet le compteur à zéro puis recalcule l’état de départ. [Simulation.cpp](../src/Simulation.cpp)

### La pose de motifs

Le planeur est stocké sous la forme `010001111`, une chaîne obtenue en mettant bout à bout les lignes `010`, `001` et `111`. `i * forme.largeur + j` transforme les coordonnées locales du motif en indice dans la chaîne. Les cases contenant `1` deviennent vivantes.

`placerMotif` commence par vérifier que le rectangle complet du motif tient dans la grille. Il parcourt ensuite les cases ciblées pour vérifier l’absence d’obstacle. La modification se fait dans le parcours suivant, une fois l’ensemble validé. Ce découpage rend la pose atomique. En cas de refus, la grille conserve tous ses états. La pose s’effectue dans le rectangle de la grille, y compris en mode torique. [Simulation.cpp](../src/Simulation.cpp)

## Cellules, voisinage et parallélisation

### Polymorphisme des états et obstacles

`EtatCellule` est abstraite parce que `estVivante() const` est virtuelle pure. `EtatVivante` retourne `true` et `EtatMorte` retourne `false`. `Cellule::estVivante` appelle la méthode de l’objet auquel son pointeur fait référence. La version exécutée dépend donc de l’état réel de la cellule. Les états usuels sont stockés dans deux objets `static` de `definirVie`. Ces objets durent pendant tout le programme et sont partagés par les cellules.

Le booléen `obstacle` indique que la valeur actuelle est figée. Lors du gel, `definirObstacle` mémorise la vie de la cellule par l’un des deux états usuels puis pose le drapeau. Lors du calcul, l’opérateur ternaire choisit `vivante` pour un obstacle et appelle la règle pour une case modifiable. Les obstacles vivants sont comptés parmi les voisines, car le comptage interroge `estVivante`. Ils apparaissent en orange et les obstacles morts en violet. [Cellule.h](../include/Cellule.h) · [Cellule.cpp](../src/Cellule.cpp) · [Grille.cpp](../src/Grille.cpp)

### Bords classiques, tore et mise à jour synchrone

`compterVoisinsVivants` examine jusqu’à huit coordonnées autour de la cellule. `positionValide` filtre les indices en dehors de la grille. En mode torique, le modulo ramène les indices qui franchissent un bord sur le bord opposé. Pour un axe de longueur deux, deux directions désignent parfois la même ligne ou colonne. Le code en invalide une. Pour un axe de longueur un, il invalide les deux directions de cet axe. Ainsi une grille de 1 × 1 a zéro voisine et chaque case d’une grille torique de 2 × 2 peut avoir trois voisines distinctes.

À chaque appel, `evoluer` crée `etatsSuivants`. La première phase lit les états présents sans les modifier. La règle donne une naissance si le nombre de voisines vivantes vaut trois. Une cellule déjà vivante survit également si elle en a exactement deux. La seconde phase affecte à chaque case le résultat enregistré. Sans cette séparation, une cellule mise à jour trop tôt modifierait le voisinage utilisé pour calculer sa voisine. [Grille.cpp](../src/Grille.cpp) · [RegleEvolution.cpp](../src/RegleEvolution.cpp)

### Lignes de code clés du calcul parallèle

- La lambda `calculerLignes(debut, fin)` lit `cellules` et écrit uniquement dans les lignes `[debut, fin[` de `etatsSuivants`. Le booléen renvoyé indique un changement dans cette tranche.
- `nombreTaches` est borné par la hauteur. Quand il vaut zéro ou un, la lambda est appelée directement sur toute la grille. Les autres valeurs divisent la hauteur en tranches contiguës. Les premières tranches reçoivent une ligne de plus si la division a un reste.
- `std::async(std::launch::async, ...)` lance les tranches en parallèle. La génération courante sert de lecture commune. Chaque tâche écrit dans des lignes différentes de `std::vector<std::vector<bool>>`, ce qui sépare aussi les bits internes aux vecteurs de chaque ligne.
- `calcul.get()` attend chaque tâche et récupère son résultat. Si une tâche lève une exception, le pas échoue avant l’affectation de la nouvelle génération. À la sortie du bloc, les autres tâches déjà lancées sont attendues par leurs `future`.
- Le dernier parcours applique les états calculés et retourne `aChange`. Le nombre total de cases parcourues reste proportionnel à `largeur × hauteur`. Le parallélisme répartit le travail entre plusieurs cœurs.

Le lanceur utilise un seul travailleur sous 16 384 cases. À partir de ce seuil, il utilise jusqu’à huit travailleurs selon le matériel, puis la grille borne le nombre de tâches à sa hauteur. Ce seuil évite les frais de lancement sur les petites grilles. Une mesure locale sur 20 générations a donné 14 ms avec un travailleur et 16 ms avec huit sur 64 × 64, puis 59 ms et 31 ms sur 128 × 128. Ces durées dépendent de la machine, du fichier et des options de compilation. Un appel moteur utilise un travailleur par défaut. Une autre règle utilisée en parallèle doit autoriser des lectures et appels concurrents. [Grille.cpp](../src/Grille.cpp) · [Lancement_mode.cpp](../src/Lancement_mode.cpp)

## Lecture guidée de l’interface graphique

### La fenêtre et la boucle d’événements

`Graphique::lancer` initialise la pause à `false` et le délai à 500 ms. `sf::VideoMode::getDesktopMode()` donne la taille du bureau. Le facteur calculé borne la taille de la fenêtre pour qu’elle s’ouvre sur l’écran. `setFramerateLimit(60)` limite la cadence de dessin. `setKeyRepeatEnabled(false)` fait correspondre un appui à une action.

La boucle principale dure tant que `fenetre.isOpen()` vaut vrai. À chaque passage, `pollEvent` extrait les événements en attente. `traiterEvenement` ferme la fenêtre, adapte la vue au redimensionnement ou délègue la traduction des touches et des clics.

```cpp
if (!enPause && simulation.etat() == Simulation::Etat::EnCours &&
    horloge.getElapsedTime() >= sf::milliseconds(delaiMs)) {
    simulation.avancer();
    vue.actualiser(simulation.grille());
    horloge.restart();
}
```

Le premier test autorise le pas automatique hors pause. Le deuxième vérifie que le modèle peut avancer. Le troisième confronte le temps écoulé et le délai demandé. Dans le bloc, le modèle avance et la vue reconstruit la géométrie des cellules. `horloge.restart()` remet le chronomètre à zéro pour le prochain pas. L’appui sur `N` appelle le même `simulation.avancer()`, depuis le traitement du clavier et pendant la pause. La cadence de rendu reste indépendante de la cadence de calcul. [Generation_graph.cpp](../Graphique/Generation_graph.cpp)

### Le placement dans la fenêtre et le clic

`Disposition_graphique.h` donne une surface logique de 976 × 650 et les rectangles du plateau et du panneau. `adapterVue` compare le rapport largeur sur hauteur de la fenêtre et celui du contenu. Il centre une zone d’affichage de bonnes proportions, avec une marge latérale ou verticale si nécessaire. Les cellules restent carrées après un redimensionnement.

Le curseur arrive en coordonnées de pixels. `mapPixelToCoords` applique la vue pour retrouver les coordonnées logiques. `celluleAuPoint` vérifie que le point appartient au rectangle de la grille, soustrait l’origine du plateau puis divise chaque coordonnée par la taille d’une case. `x` désigne la colonne et `y` la ligne. Les méthodes de `Simulation` reçoivent d’abord la ligne, puis la colonne. Un point en dehors de la grille donne `std::nullopt`. [Disposition_graphique.h](../Graphique/Disposition_graphique.h) · [Vue_grille.cpp](../Graphique/Vue_grille.cpp)

### La composition de l’image

`VueGrille` adapte la taille des cases aux dimensions de la grille et centre le plateau dans sa carte. `actualiser` parcourt le modèle après une modification ou une génération. Il compte les cellules vivantes et crée quatre sommets par case vivante ou obstacle. Ces sommets sont regroupés dans une seule `sf::VertexArray`. La boucle graphique peut donc dessiner la géométrie courante en un appel pour les cellules, et réutiliser cette géométrie entre deux générations.

`PanneauCommandes` charge une fois la police Tuffy incluse dans le projet. `dessiner` utilise les valeurs de `Simulation` pour calculer le compteur, le statut et la progression vers la limite. `dessinerRaccourci` place un rectangle derrière le nom de la touche. Les flèches sont trois segments dessinés avec SFML, ce qui assure leur affichage avec cette police. L’état de fin est visible dans le panneau et dans le titre de la fenêtre. [Vue_grille.cpp](../Graphique/Vue_grille.cpp) · [Panneau_commandes.cpp](../Graphique/Panneau_commandes.cpp)

Chaque image suit quatre appels dans le même ordre. `clear` pose le fond, `vue.dessiner` ajoute la grille, `panneau.dessiner` ajoute les informations et `display` affiche l’image complète. Lorsque le calcul se termine, la boucle continue d’exécuter ces appels et de répondre à la fermeture manuelle. [Generation_graph.cpp](../Graphique/Generation_graph.cpp)

## Tests automatisés

`make test` compile un exécutable de tests qui utilise le modèle et les fonctions de lecture et d’écriture sans ouvrir SFML. Le Makefile partage les objets du moteur entre le programme et les tests.

```cpp
void verifierEvolution(Grille grille, const EtatGrille& grilleAttendue, unsigned int iterations,
                       const std::string& contexte, unsigned int travailleurs = 1) {
    for (unsigned int iteration = 0; iteration < iterations; ++iteration) {
        grille.evoluer(conway, travailleurs);
    }
    verifierGrille(grille, grilleAttendue, contexte + " après " + std::to_string(iterations)
                   + " génération(s)");
}
```

`Grille grille` reçoit une copie pour que deux tests puissent repartir du même état. `grilleAttendue` décrit le résultat préparé à l’avance. Le compteur de boucle réalise exactement le nombre de pas reçu. `verifierGrille` compare les dimensions puis l’état de chaque case. Dans la suite, `V` et `M` représentent les obstacles vivants et morts. La lecture des fichiers d’entrée utilise les valeurs 0 et 1 de l’énoncé.

Les cas couvrent notamment 0, 1, 2 et 17 générations d’un clignotant, un bloc stable, des bords, les petits tores, les obstacles, une grille rectangulaire, des fichiers invalides, le redémarrage et la pose atomique. La suite compare le résultat séquentiel au résultat parallèle et vérifie qu’une exception dans une tâche laisse la grille intacte. [tests/test_jeu.cpp](../tests/test_jeu.cpp) · [Makefile](../Makefile)

## Lire les diagrammes pendant l’oral

- **Diagramme de classes.** Le losange plein indique la composition. `Simulation` contient ses deux grilles, et `Grille` contient ses cellules. Le triangle vide marque l’héritage des états et des règles. [Afficher le diagramme](uml/classes.svg) · [Source PlantUML](uml/classes.puml)
- **Diagramme d’activité.** Il suit la validation des arguments, le choix du mode, les deux boucles et leurs conditions de sortie. [Afficher le diagramme](uml/activite.svg) · [Source PlantUML](uml/activite.puml)
- **Diagramme de séquence.** Il suit un appel à `avancer` depuis le mode sélectionné jusqu’à `Grille::evoluer`, puis le retour du booléen de changement à `Simulation`. [Afficher le diagramme](uml/sequence.svg) · [Source PlantUML](uml/sequence.puml)

## Trame de démonstration orale

1. Montrer la matrice d’entrée et ouvrir la fenêtre avec `make run-graphique "FICHIER=Grille/grille.txt" ITERATIONS=50`. Expliquer que la génération 0 correspond à la lecture du fichier.
2. Changer le délai avec les flèches. Appuyer sur Espace, puis sur N. Montrer que le compteur avance d’une unité.
3. Pointer une zone libre et insérer un motif. Figer une case avec le clic droit, basculer le tore avec T et redémarrer avec R. Expliquer quel objet traite chaque action.
4. Présenter le diagramme de séquence en suivant le calcul d’une génération. Montrer le rôle des états temporaires et de `future.get()`.
5. Exécuter `make test`. Expliquer l’oracle du clignotant en montrant les trois cellules qui passent de l’horizontale à la verticale après un pas.

Pour expliquer le projet en une phrase, le mode graphique traduit les actions en opérations sur une simulation qui applique la même règle et les mêmes conditions d’arrêt que le mode console.
