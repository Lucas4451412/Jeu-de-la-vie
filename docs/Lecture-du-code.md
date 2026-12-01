# Lecture annotée du code du Jeu de la vie

Les numéros suivent les sources commentées dans le projet. Ouvre le fichier indiqué, puis utilise `Ctrl+G` pour aller à la ligne voulue.

## Conventions de lecture

- Les fichiers C++ et les classes utilisent PascalCase, comme `VueGrille.cpp` et `VueGrille`. Les méthodes commencent par une minuscule, comme `getHauteur`.
- Un `#include` rend des déclarations disponibles dans le fichier compilé. `#pragma once` demande de traiter le contenu d’un en-tête une seule fois par unité de traduction.
- Une déclaration comme `class Grille;` annonce le nom d’une classe. Elle suffit pour déclarer une référence ou un pointeur vers ce type. Un membre stocké par valeur nécessite la définition complète de la classe.
- Une signature dans un `.h` indique le nom, les paramètres et le type de retour. Le préfixe `NomDeClasse::` relie le corps de la méthode dans le `.cpp` à cette déclaration.
- `T&` désigne une référence vers un objet existant. `const T&` donne un accès en lecture via cette référence. Le `const` placé à la fin d’une signature demande au compilateur de traiter l’objet courant comme constant pendant l’appel.
- `public` rend les opérations accessibles aux appelants. `private` les réserve à l’implémentation de la classe et à ses amis éventuels.
- Dans une décision, `!` inverse un booléen, `&&` demande que les deux conditions soient vraies et `||` demande qu’au moins une le soit. L’évaluation s’arrête quand le résultat est déjà connu. `condition ? a : b` sélectionne `a` ou `b`.
- Les accolades délimitent les blocs et la durée de vie des variables locales. Les lignes vides séparent les groupes d’instructions. Les repères associent les lignes d’une signature ou d’une même expression sur plusieurs lignes.

## Du point d’entrée au mode choisi

### src/Main.cpp

| Ligne | Explication |
| --- | --- |
| 1 | Charge la déclaration de `LancerJeu`. |
| 4 | Déclare le point d’entrée de l’application. `argc` compte les arguments, y compris le nom du programme. `argv` contient les chaînes correspondantes. |
| 5 | Construit un objet `LancerJeu` local pour cette exécution. |
| 7 | Transmet les arguments à `executer`. La valeur retournée par le lanceur devient le code de sortie de l’application. |
| 8 | Termine le corps de `main`. L’objet local `jeu` est détruit au retour de la fonction. |

[Ouvrir Main.cpp](../src/Main.cpp)

### include/LancementMode.h

| Lignes | Explication |
| --- | --- |
| 1 et 3 | Protège l’en-tête et inclut le type `std::string`, utilisé pour stocker les textes des options. |
| 6–9 | Déclare la classe et son point d’entrée public `executer` avec les arguments du programme. Le résultat est un entier pour le code de sortie. |
| 12 | Définit la valeur de 500 commune aux modes. `static` l’associe à la classe et `constexpr` en fait une constante utilisable dès la compilation. |
| 13–14 | Déclare les deux modes. Chaque méthode lit un chemin fourni par référence constante et accepte une limite. L’argument par défaut est utilisé quand l’appelant fournit seulement le fichier. |
| 16–23 | Déclare la structure privée `Options`. Les lignes 19 à 22 initialisent respectivement le mode, le fichier, la limite et la demande d’aide. Construire `Options` initialise directement ces quatre valeurs. |
| 25 | Déclare l’analyse des arguments. Le résultat est une structure `Options` complète. |
| 26 | Déclare la conversion de la limite écrite dans le terminal en un entier positif ou nul. |
| 27 | Déclare la méthode qui écrit l’aide dans le terminal. |

[Ouvrir LancementMode.h](../include/LancementMode.h)

### src/LancementMode.cpp

| Lignes | Explication |
| --- | --- |
| 1 | Inclut son propre en-tête pour que le compilateur vérifie la correspondance entre déclarations et définitions. |
| 3–4 | `<charconv>` fournit `std::from_chars` et `<chrono>` fournit les durées du mode console. |
| 5–9 | `<exception>` donne le type intercepté lors du lancement. `<iostream>` donne les flux de sortie et `<stdexcept>` donne `std::invalid_argument`. `<thread>` fournit `sleep_for` pour l’attente en console. `<utility>` donne `std::move`. |
| 11–14 | Ajoute les déclarations concrètes de la fenêtre, de la règle de Conway, de la simulation et des fonctions de lecture, d’écriture et d’affichage de la grille. |

#### Lignes 16 à 36, exécution et traitement des erreurs

| Lignes | Explication |
| --- | --- |
| 16–18 | Définit `executer`. Le bloc `try` commence avant la lecture des options afin de traiter aussi les erreurs d’arguments. `const Options` stocke les valeurs choisies pour cette exécution. |
| 19–22 | Si `aide` vaut vrai, écrit l’aide puis retourne le code de succès `0`. |
| 23–26 | Lance le graphique avec le chemin et la limite pour `graphique` ou `tous`. L’appel reste actif tant que la fenêtre est ouverte. |
| 27–29 | Lance ensuite la console pour `console` ou `tous`. Les deux `if` sont indépendants, donc `tous` passe dans les deux blocs. |
| 30–34 | Intercepte par référence constante les exceptions standard. `what()` expose le message, `std::cerr` l’écrit sur la sortie d’erreur et `return 1` signale l’échec au terminal. |
| 35 | Retourne `0` quand les modes demandés se sont terminés normalement. |

#### Lignes 38 à 91, lecture des options

| Lignes | Explication |
| --- | --- |
| 38–43 | `LancerJeu::Options` est le type imbriqué retourné. La variable reçoit les valeurs par défaut de l’en-tête. Avec seulement le nom du programme, le retour conserve ces valeurs. |
| 45–49 | Lit le premier argument donné par l’utilisateur. Les deux orthographes de l’aide activent le booléen `aide` et terminent la lecture. |
| 50–54 | Vérifie que le mode fait partie des trois valeurs acceptées. Une valeur inconnue déclenche une exception. Un mode valide est copié dans `options.mode`. |
| 56–60 | Parcourt les arguments après le mode. Deux booléens servent à reconnaître une répétition du fichier ou de la limite. |
| 61–64 | Reconnaît `--iterations`. Le test vérifie que cette option arrive une seule fois et qu’un argument suivant existe. |
| 65–68 | `++i` passe immédiatement au texte de la limite. La méthode `lireLimiteIterations` le convertit. La prochaine incrémentation du `for` mènera à l’argument situé après cette valeur. |
| 69–77 | Pour un argument de fichier, signale une répétition ou mémorise le chemin. Une fois les arguments consommés, renvoie les options retenues. |
| 79–84 | `from_chars` lit entre le premier caractère et la position juste après le dernier. Il place l’entier lu dans `limite`. |
| 85–91 | Le code vérifie que la conversion a réussi, que tout le texte a été lu et que le nombre est positif ou nul. Par exemple, `12abc` échoue parce que la conversion s’arrête sur `a`. Un entier hors plage déclenche également une erreur. |

#### Lignes 93 à 138, préparation des deux modes

| Lignes | Explication |
| --- | --- |
| 93–98 | Écrit la syntaxe, les valeurs par défaut et les variables Make. L’opérateur `<<` enchaîne les chaînes, le nombre de générations et les sauts de ligne `\n`. |
| 99–102 | Pour le graphique, charge la grille et crée la règle de Conway. |
| 103–108 | `std::move` permet de transmettre le tableau sans le recopier à cet appel. La règle reste un objet local vivant pendant toute la simulation. `Graphique` utilise la même simulation par référence jusqu’à la fermeture de la fenêtre. |
| 110–117 | Pour la console, fixe l’attente à 500 ms, relit le fichier et active le tore sur cette nouvelle grille. En mode `tous`, cette lecture repart du fichier fourni. |
| 118–121 | Instancie la même règle et une nouvelle simulation. |
| 123–127 | Tant que la simulation est `EnCours`, attend puis demande exactement un pas. La décision de fin est prise dans `Simulation`. |
| 129–130 | Écrit le résultat de ce pas. L’appel actuel transmet le chemin d’entrée à `ecrireGrille`. Le travail de groupe sur l’export `_out` porte sur cette partie. |
| 132–133 | Émet les séquences ANSI déjà utilisées dans la console. La première demande d’effacer l’affichage et la seconde replace le curseur en haut à gauche. |
| 135–138 | Affiche le numéro réel issu de `Simulation` et transmet une référence constante à sa grille pour l’affichage. |

[Ouvrir LancementMode.cpp](../src/LancementMode.cpp)

## La simulation et ses commandes

### include/Simulation.h

| Lignes | Explication |
| --- | --- |
| 1–8 | L’en-tête inclut `Grille.h` parce que la simulation possède deux grilles. Une déclaration anticipée suffit pour la règle, qui est utilisée par référence. |
| 10–14 | `Etat` indique si la simulation peut encore avancer ou pourquoi elle s’est arrêtée. `Motif` propose trois formes. Le constructeur reçoit la grille, la règle et la limite. |
| 16–22 | Les deux premières méthodes font avancer ou redémarrer le calcul. Les suivantes exposent les données utiles à l’affichage. `grille()` donne un accès en lecture seule à la grille courante. |
| 24–28 | Ces commandes modifient une case, le voisinage ou un groupe de cellules. Les deux indices indiquent la ligne puis la colonne. Pour un motif, ils désignent son coin supérieur gauche. |
| 30–41 | La classe garde sa grille de départ pour le redémarrage. Elle conserve une référence vers la règle fournie par le lanceur. Le compteur commence à zéro. |

[Ouvrir Simulation.h](../include/Simulation.h)

### src/Simulation.cpp

#### Lignes 8 à 58, progression et consultations

| Lignes | Explication |
| --- | --- |
| 8–17 | La liste après le deux-points initialise les membres. La grille de départ est copiée, puis `std::move` permet à la grille courante de récupérer le tableau reçu. Une limite négative provoque une erreur. Zéro donne immédiatement l’état `LimiteAtteinte`. |
| 19–23 | `avancer` quitte la fonction si le calcul est déjà arrêté. |
| 24–33 | `Grille::evoluer` calcule et applique un pas. Le compteur augmente après le calcul. Si rien n’a changé, l’état devient `Stable`. Si la grille a changé, la limite détermine si elle peut encore avancer. |
| 35–42 | `redemarrer` copie la grille initiale, lui applique la topologie courante, remet le compteur à zéro et vérifie si la limite permet un premier pas. |
| 44–58 | Ces méthodes renvoient la grille, la génération, la limite ou l’état. Le `const` final garantit que ces consultations gardent l’objet en lecture seule. |

#### Lignes 60 à 89, modifications individuelles

| Lignes | Explication |
| --- | --- |
| 60–72 | Vérifie la case avant de consulter sa vie. Avec `!vivante`, une case vivante devient morte et une case morte devient vivante. La grille peut refuser la modification si la case est figée. |
| 74–83 | Consulte la propriété d’obstacle puis l’inverse. Le gel et la libération conservent la vie de la case. |
| 85–89 | Inverse le mode torique. Comme le voisinage a changé, une grille stable peut redevenir active si elle dispose encore de générations. |

#### Lignes 91 à 165, pose d’un motif

| Lignes | Explication |
| --- | --- |
| 91–118 | Chaque chaîne représente une ligne. Pour le planeur, on peut lire directement `010`, `001`, puis `111`. `std::array` fournit trois places et `hauteurMotif` indique combien sont utilisées. Les `string_view` donnent accès au texte constant. |
| 120–126 | La longueur de la première ligne donne la largeur du motif. Le rectangle doit tenir entièrement dans la grille, quel que soit le mode de voisinage. |
| 128–144 | Premier parcours. Une case marquée `1` doit être libre. En ajoutant le décalage de la case dans le motif à son point de départ, on obtient les indices dans la grille. Un obstacle fait sortir de la fonction avant toute modification. |
| 146–156 | Deuxième parcours. Une fois la vérification terminée, les `1` deviennent vivants et les `0` conservent leur état. |
| 158–165 | Après une modification réussie, la simulation repasse à `EnCours` si le compteur est inférieur à la limite. À la limite, le calcul reste arrêté. |

Par exemple, poser le planeur en ligne 4, colonne 5 place son premier `1` en ligne 4, colonne 6. Les indices commencent à zéro.

[Ouvrir Simulation.cpp](../src/Simulation.cpp)

## Les cellules, la grille et les règles

### La structure d’une cellule dans `Cellule.h`

- `EtatCellule` est une classe abstraite. Les classes `EtatVivante` et `EtatMorte` fournissent les deux réponses à `estVivante()`. Le mot-clé `override` fait vérifier au compilateur qu’elles implémentent bien la méthode virtuelle attendue. [L4–11](../include/Cellule.h#L4-L11) · [L44–56](../include/Cellule.h#L44-L56)
- `friend class Grille` permet à la grille d’appeler la méthode privée `definirVie`. Le pointeur `etat` désigne un objet d’état qui doit rester en vie pendant son utilisation. Le booléen `obstacle` décrit le gel indépendamment de la vie de la cellule. [L14–26](../include/Cellule.h#L14-L26)
- Les opérations publiques permettent de connaître la vie, changer l’état d’une cellule modifiable et consulter ou modifier son gel. [L28–39](../include/Cellule.h#L28-L39)

### Les changements d’état et le gel dans `Cellule.cpp`

| Lignes | Explication |
| --- | --- |
| 3–10 | Une cellule commence morte. Pour connaître son état, elle appelle `estVivante()` sur l’objet désigné par son pointeur. |
| 12–16 | La cellule accepte une nouvelle adresse lorsque son drapeau d’obstacle vaut faux. |
| 18–29 | Deux objets `static` incarnent les états. Ils durent jusqu’à la fin du programme et sont partagés par les cellules. Le `if` transmet l’adresse de l’objet choisi. Les deux adresses sont compatibles avec `EtatCellule*` grâce à l’héritage. |
| 31–43 | Au moment du gel, le code mémorise la vie dans un état partagé avant de poser le drapeau. Une modification ultérieure d’un ancien objet d’état fourni par l’appelant n’affecte donc pas l’obstacle. |
| 45–51 | L’état vivant répond toujours `true`. L’état mort répond toujours `false`. |

[Ouvrir Cellule.cpp](../src/Cellule.cpp)

### Les méthodes publiques de `Grille.h`

- `activerModeTorique` choisit le voisinage utilisé pour la génération suivante. L’argument par défaut `true` permet d’activer le tore avec un appel sans paramètre. [L29–31](../include/Grille.h#L29-L31)
- `positionValide` contrôle les indices. `getCellule` permet de consulter la cellule sur place par référence constante. [L36–42](../include/Grille.h#L36-L42)
- Les méthodes de modification renvoient un booléen de réussite. `evoluer` renvoie un booléen indiquant si une cellule a changé. [L44–55](../include/Grille.h#L44-L55)

### La topologie et les modifications dans `Grille.cpp`

| Lignes | Explication |
| --- | --- |
| 17–30 | Le booléen torique choisit le voisinage. Un indice valide est au moins zéro et strictement inférieur à la taille de l’axe. |
| 35–63 | Calcule les indices voisins. Avec le tore, le reste de la division ramène les indices sur les bords opposés. Les dimensions 1 et 2 demandent un traitement particulier pour compter chaque voisine une seule fois. |
| 65–96 | Le comptage lit chaque position valide autour de la case. Un obstacle vivant contribue au total. |
| 108–126 | L’accès en lecture signale une erreur pour un indice hors grille. La modification par pointeur refuse les indices invalides, une adresse nulle et les obstacles. |
| 128–145 | La modification de la vie utilise les deux états partagés. La commande de gel peut agir sur un obstacle existant afin de le libérer. |

### Le calcul d’une génération dans `Grille.cpp`

| Lignes | Explication |
| --- | --- |
| 147–150 | Prépare un tableau de la même taille que la grille pour les nouveaux états. Le booléen `aChange` commence à faux. |
| 152–169 | Parcourt les cases ligne par ligne. Les obstacles gardent leur état. Pour les autres cases, la règle décide à partir de la vie actuelle et du nombre de voisines vivantes. Une différence fait passer `aChange` à vrai. |
| 171–179 | Une deuxième boucle applique les résultats à la grille. La méthode retourne le booléen `aChange`, utilisé par la simulation pour détecter la stabilité. |

Le tableau intermédiaire donne à tous les calculs la même grille de départ. [Grille::evoluer](../src/Grille.cpp#L147-L179)

### Le contrat dans `RegleEvolution.h`

- La grille fournit l’état initial et le nombre de voisines vivantes. Une règle retourne l’état à la génération suivante. [L4–11](../include/RegleEvolution.h#L4-L11)
- `RegleConway` implémente la naissance avec trois voisines et la survie avec deux ou trois. Son résultat dépend uniquement des deux paramètres. [L13–18](../include/RegleEvolution.h#L13-L18) · [RegleEvolution.cpp](../src/RegleEvolution.cpp)

## L’interface graphique

`Graphique` interprète les commandes, `VueGrille` dessine les cellules et `PanneauCommandes` affiche les informations de la simulation. Les trois classes travaillent sur les données du même objet `Simulation`.

### [DispositionGraphique.h](../Graphique/DispositionGraphique.h)

| Lignes | Explication |
| --- | --- |
| 1–15 | Le `namespace Disposition` regroupe le repère logique et les zones de dessin. Les rectangles SFML s’écrivent dans l’ordre gauche, haut, largeur, hauteur. `inline` permet de partager ces définitions dans l’en-tête. |
| 17–31 | Les couleurs sont exprimées en rouge, vert et bleu. Les trois teintes d’état servent aux cellules et à la légende. |

### [GenerationGraph.h](../Graphique/GenerationGraph.h)

| Lignes | Explication |
| --- | --- |
| 1–17 | L’interface publique reçoit la simulation par référence. La fenêtre travaille ainsi sur l’objet créé par le lanceur. |
| 19–28 | Les méthodes privées adaptent la vue et traitent les événements. Pour une touche ou un clic, le retour `true` indique que la vue de grille doit être actualisée. |
| 30–35 | Le délai initial vaut 500 ms. Le mode pause et le message appartiennent à l’interface. |

### [GenerationGraph.cpp](../Graphique/GenerationGraph.cpp)

| Lignes | Explication |
| --- | --- |
| 13–21 | Initialise la session et crée la fenêtre en plein écran avec la résolution actuelle du bureau. |
| 22–37 | Limite les images à 60 par seconde, désactive la répétition des touches et prépare la vue. Si le chargement de la police échoue, le plateau utilise aussi la place qui aurait servi au panneau. |
| 39–48 | Lit les événements SFML avant le calcul. Un événement de fermeture met fin à la boucle. |
| 50–58 | La condition d’avance automatique combine un état `EnCours`, une pause inactive et le délai écoulé. Après `avancer()`, le code prépare les nouveaux carrés dessinés et redémarre l’horloge. |
| 59–75 | Le titre est actualisé quand son texte change. À chaque image, le pointeur en pixels est converti en coordonnées de dessin. La scène est dessinée même si le calcul est arrivé à sa fin. |
| 77–101 | `adapterVue` calcule le rapport de largeur sur hauteur dans les deux repères. Dans `zoneDessin`, `1` représente une dimension complète de la fenêtre. Des marges égales centrent le contenu et gardent les cases carrées. Dessin et clics utilisent cette vue. |
| 103–133 | Le `switch` sélectionne le traitement à partir du type d’événement. Échap ferme la fenêtre directement. Une commande qui renvoie `true` actualise la grille et relance l’horloge. |
| 135–156 | Les flèches changent le délai de 50 ms en gardant les bornes de 50 et 2 000 ms. |
| 157–170 | Espace inverse la pause et repart d’un délai complet. N appelle une seule fois `avancer()` quand la pause est active et que la simulation peut encore avancer. |
| 171–196 | R redémarre la simulation et enlève la pause. T change la topologie. La rangée de chiffres et le pavé numérique permettent de choisir les mêmes motifs. |
| 197–213 | La case sous la souris indique l’origine du motif. Un `optional` vide signifie que la souris est hors du plateau. Les coordonnées SFML sont lues en colonne puis ligne. Le modèle valide le placement et l’interface affiche la cause d’un refus. |
| 215–242 | Convertit le point enregistré au moment du clic. Un clic droit gèle ou libère la case. Un clic gauche fait basculer sa vie si elle est modifiable. |
| 244–253 | Le titre conserve la fin du calcul, la pause ou le délai courant selon l’état. |

Avec **Espace → N → Espace**, la première touche active la pause. N change la génération et actualise l’image. Le deuxième Espace autorise de nouveau la boucle à faire avancer la simulation automatiquement.

### [VueGrille.h](../Graphique/VueGrille.h)

| Lignes | Explication |
| --- | --- |
| 18–30 | Le constructeur prépare la géométrie des cases. `actualiser` lit les états à afficher et `dessiner` réutilise les formes préparées. |
| 31–41 | La classe conserve le plateau et deux groupes de sommets. SFML dessine les traits ensemble et les carrés ensemble. |

### [VueGrille.cpp](../Graphique/VueGrille.cpp)

| Lignes | Explication |
| --- | --- |
| 14–42 | Calcule la place disponible après les marges. La largeur et la hauteur permettent chacune de calculer un côté de case. On garde le plus petit et on partage l’espace libre pour centrer le plateau. |
| 43–58 | Si les cases sont assez grandes, prépare les traits verticaux puis horizontaux. Chaque segment a deux extrémités. Le premier appel à `actualiser` prépare les cellules. |
| 60–78 | Efface les anciens carrés et remet le compteur à zéro. Un obstacle vivant compte parmi les vivantes. Une case morte libre laisse le fond visible. |
| 79–98 | Choisit la couleur de la case, puis transforme sa colonne et sa ligne en position. Le retrait laisse un peu d’espace autour du carré. Quatre sommets décrivent les quatre coins. |
| 100–121 | Dessine la carte, le fond, les traits et les cellules. Si la souris est au-dessus d’une case, ajoute un cadre transparent dont la bordure se trouve à l’intérieur de la case. |
| 123–136 | Soustrait l’origine du plateau puis divise par le côté d’une case. Une distance de 2,7 cases donne l’indice 2. `std::min` protège l’indice des arrondis près du bord. |

### [PanneauCommandes.h](../Graphique/PanneauCommandes.h)

| Lignes | Explication |
| --- | --- |
| 19–27 | `estDisponible` indique si la police a été chargée. `dessiner` reçoit les informations à afficher avec la simulation en lecture seule. |
| 29–44 | Les méthodes privées dessinent les informations de la grille, la progression et les raccourcis. Les autres méthodes construisent les éléments réutilisés comme un texte, une flèche ou une pastille. |
| 46–49 | La police appartient au panneau pendant toute la durée pendant laquelle les textes l’utilisent. |

### [PanneauCommandes.cpp](../Graphique/PanneauCommandes.cpp)

SFML stocke les positions en `float`. Le suffixe de `20.f` donne explicitement ce type. Dans `const float taillePastille = 12;`, C++ convertit le nombre entier dans le type déjà déclaré à gauche. Le repère utilise `x` vers la droite et `y` vers le bas.

| Lignes | Explication |
| --- | --- |
| 11–24 | Les constantes nomment la marge, la hauteur et l’espacement. Le constructeur charge la police une fois par ouverture. |
| 26–48 | Vérifie la présence de la police. Dessine les informations de la grille puis le fond du panneau. Appelle les méthodes de progression et de commandes. |
| 50–70 | Affiche le titre, les dimensions, le nombre de vivantes, un éventuel message et les trois entrées de légende. Les textes `L"..."` sont des chaînes larges. `std::to_wstring` permet d’y joindre les nombres. |
| 72–98 | Lit les valeurs du moteur. La pause reçoit sa propre couleur. Pour une simulation arrêtée, le texte indique la stabilité ou la limite atteinte. |
| 99–120 | Dessine le fond de la barre, puis la portion correspondant à la génération actuelle. Le calcul en `float` donne par exemple 0,4 pour 2 sur 5. À la limite zéro, la barre est pleine. Le délai et le type de voisinage sont affichés sous la barre. |
| 122–163 | Affiche les touches, les actions de souris, les motifs et le raccourci Échap. Une seule valeur d’espacement permet d’aligner les lignes. Le raccourci N est mis en évidence lorsque le pas à pas est disponible. |
| 165–175 | Prépare un texte SFML avec le contenu, la police, la position, la couleur et éventuellement le gras. |
| 177–204 | Donne au pavé une largeur selon le nombre de caractères, avec un minimum. La couleur indique si la commande est active. Le centre s’obtient en ajoutant la moitié des dimensions à la position du coin. |
| 205–219 | Mesure le rectangle du texte avec `getLocalBounds`. Le milieu horizontal est `left + width / 2`. `setOrigin` choisit ce milieu comme ancrage et `setPosition` l’aligne avec le centre du pavé. Le libellé de la commande est à droite. |
| 221–241 | Les flèches ont trois segments. Pour dessiner la flèche vers le haut, on inverse le signe des décalages verticaux. SFML relie chaque paire de sommets. |
| 243–254 | Le texte de la légende commence après le carré de 12 unités et un espace de 8 unités. |

## La compilation et les cibles Make

GNU Make lit ce fichier depuis la racine du dépôt. [Makefile](../Makefile)

### Les options de compilation et d’édition des liens

| Lignes | Explication |
| --- | --- |
| 1–4 | Les fichiers `.cpp` donnent des objets `.o`, qui sont ensuite assemblés pour créer un exécutable. `?=` fixe les options par défaut si la variable est encore indéfinie. Le projet utilise C++17, des avertissements et les trois bibliothèques SFML. |

### Le compilateur et les bibliothèques sous Windows

| Lignes | Explication |
| --- | --- |
| 6–24 | Sous Windows, le suffixe des exécutables est `.exe`. `wildcard` recherche les fichiers installés. Un compilateur explicitement fourni à Make garde la priorité. |
| 26–38 | MinGW natif utilise `cmd.exe` et les chemins Windows. MSYS2 utilise son interpréteur et `cygpath` pour retrouver les bibliothèques. Le `PATH` transmis aux recettes permet à l’exécutable de trouver les DLL. |
| 40–44 | `-I` indique où trouver les en-têtes SFML et `-L` indique où trouver ses bibliothèques à la liaison. |

### Les objets, les en-têtes et les répertoires

| Lignes | Explication |
| --- | --- |
| 46–61 | `wildcard` trouve les sources de l’application et `patsubst` transforme leurs chemins. Par exemple, `src/Grille.cpp` donne `build/src/Grille.o`. Le programme de test possède un autre `main` et réutilise les objets du moteur. |
| 63–76 | `.PHONY` déclare les cibles qui servent de commandes. `.DELETE_ON_ERROR` retire une cible de compilation devenue incomplète. `all` demande l’application. Dans une recette, `$@` représente la cible et `$^` ses dépendances. |
| 78–88 | Les trois règles sélectionnent les options selon le dossier de la source. `%` correspond au nom commun du fichier, `$<` au premier fichier requis. Le chemin après la barre verticale indique le dossier à créer si besoin. `-MMD -MP` permet à Make de suivre les inclusions d’en-têtes. |
| 90–99 | Prépare d’abord le dossier parent. Les commandes de création diffèrent selon l’interpréteur. |
| 135–138 | Convertit les chemins d’objets en chemins de dépendances `.d` et supprime les doublons. Le tiret dans `-include` autorise leur absence à la première compilation. |

### Les commandes de lancement et le passage de la limite

| Lignes | Explication |
| --- | --- |
| 101–111 | Les arguments `FICHIER` et `ITERATIONS` sont ajoutés quand leur valeur est fournie. Les guillemets protègent les espaces du chemin. La valeur `0` produit bien l’argument `--iterations 0`. |
| 113–121 | Les trois cibles de lancement passent respectivement `tous`, `console` ou `graphique` au même exécutable. En mode `tous`, la console démarre après la fermeture de la fenêtre. |
| 123–125 | `test` compile et exécute la suite de tests. Un code de sortie non nul est signalé par Make. |
| 127–133 | `clean` supprime les fichiers générés sous `build`. |

La commande `make run-graphique "FICHIER=Grille/grille.txt" ITERATIONS=120` transmet le mode, le chemin du fichier et une limite de 120 générations. Le lanceur utilise 500 par défaut. [LancementMode.h](../include/LancementMode.h#L12)

## Les tests unitaires

Les tests attendent des grilles écrites à la main. Chaque attente peut être lue comme une petite carte de cellules. [tests/TestJeu.cpp](../tests/TestJeu.cpp)

### Les données et les vérifications

| Lignes | Explication |
| --- | --- |
| 19–32 | Le type `EtatGrille` donne un nom à un vecteur de lignes de texte. Les caractères `0` et `1` décrivent les cases ordinaires. `V` et `M` décrivent les obstacles vivants et morts. `exiger` lève une exception à la première condition fausse. |
| 34–53 | `creerGrille` valide les dimensions, crée les cellules et prépare leur état. Pour un obstacle vivant, la cellule devient d’abord vivante puis est figée. |
| 55–77 | `lireEtat` retransforme une grille C++ en matrice de caractères pour faciliter les comparaisons. |
| 79–96 | `verifierGrille` vérifie les dimensions puis compare les cases. Son message permet de retrouver la première différence. |
| 98–108 | `verifierEvolution` prend une grille de départ, une grille attendue et un nombre de générations. Il copie la grille pour que d’autres tests puissent repartir de la même situation. Il appelle ensuite le vrai moteur le nombre de fois demandé. |

### Les scénarios du modèle

| Lignes | Explication |
| --- | --- |
| 110–151 | Un clignotant horizontal devient vertical après un pas puis redevient horizontal au suivant. Les tests vérifient les orientations attendues pour zéro, un, deux et dix-sept pas. Le bloc devrait rester identique et produire le booléen `false`. |
| 153–183 | Compare bords classiques et toriques sur une grille rectangulaire. Les cas 1 × 1 et 2 × 2 vérifient que le tore ne crée ni voisinage avec soi-même ni doublon. Une petite règle spécialisée rend observable le nombre de voisines du cas 1 × 1. |
| 185–201 | Vérifie que le gel bloque les modifications. Un obstacle vivant compte dans le voisinage et conserve son état. Retirer le gel rend de nouveau possible la naissance d’une cellule. |
| 203–213 | Le modèle de fonction `verifierException` reçoit le type d’exception attendu et une action. Le test réussit si l’action lève ce type. |
| 215–242 | Vérifie la stabilité, la limite, la priorité de l’état stable lorsque les deux arrivent au même pas et la limite nulle. Une limite négative doit être refusée. |
| 244–264 | Une modification réactive une grille stable. Un redémarrage remet le compteur à zéro et restaure les cellules d’origine avec la topologie courante. |
| 266–282 | Vérifie les trois motifs et deux refus. Un motif hors grille ou qui touche un obstacle sur une case à remplir doit laisser la grille intacte. |

### Les fichiers et la reprise après une erreur

| Lignes | Explication |
| --- | --- |
| 284–332 | `FichierTemporaire` réserve un répertoire pour l’essai. Un seul objet possède ce répertoire. Son destructeur le nettoie en quittant le bloc, y compris si un test lève une exception. |
| 334–362 | Vérifie la lecture d’une grille rectangulaire, la relecture d’une grille écrite et le traitement des entrées invalides. Ces essais utilisent le fichier temporaire. |
| 364–386 | Une règle spécialisée lève une exception pendant le calcul. Le test vérifie que la grille conserve toute sa génération d’origine et peut évoluer lors d’un nouvel appel. |
| 391–407 | Le `main` des tests lance les scénarios. Il renvoie `0` quand tous ont réussi ou `1` après avoir affiché le contexte d’un échec. |

## Les sources des diagrammes UML

Les fichiers `.puml` décrivent les diagrammes avec des instructions PlantUML. Les rendus `.svg` donnent la vue à consulter pendant la soutenance.

Dans les trois sources, `@startuml` et `@enduml` encadrent le diagramme. Les lignes `skinparam` règlent l’apparence. `backgroundColor` donne le fond, `defaultFontName` la police, `defaultFontColor` et `defaultFontSize` les réglages du texte. `titleFontSize` et `titleFontColor` ciblent le titre. `shadowing false` retire l’ombre et `ArrowColor` règle les flèches. Les réglages groupés comme `skinparam class { ... }` s’appliquent à un type de forme.

### docs/uml/classes.puml

| Lignes | Explication |
| --- | --- |
| 1–3 | Ouvre le diagramme et demande à PlantUML d’utiliser Smetana pour le placement des formes. |
| 5–12 | Règle les couleurs générales, la police, le titre, les ombres et les flèches. |
| 13 | Affiche les symboles de visibilité des membres en texte. `+` représente `public` et `-` représente `private`. |
| 14–19 | Règle le fond, les contours et le texte des blocs de classes. |
| 20–24 | Règle le contour, la couleur du titre et le gras des regroupements en packages. |
| 26–28 | Donne le titre, masque les compartiments vides et masque les icônes rondes de type. |
| 30–34 | Déclare le bloc du lanceur et ses trois opérations publiques, dont le résultat entier de `executer`. |
| 37–42 | Ouvre le package graphique et montre le délai et la pause privés avec l’opération de lancement publique de `Graphique`. |
| 44–48 | Donne les trois opérations de `VueGrille` qui reconstruisent le plateau, localisent une case et dessinent la vue. |
| 50–54 | Affiche la disponibilité et le dessin du panneau, puis ferme le package graphique. Les points de suspension abrègent les paramètres de rendu. |
| 57–72 | Crée le package métier. Le bloc `Simulation` montre ses compteurs et son statut privés, puis les opérations publiques que le lanceur et la fenêtre utilisent. |
| 74–84 | Déclare les deux énumérations avec leurs trois valeurs. `as` attribue un alias utilisé dans les relations. |
| 86–96 | Montre les dimensions, la topologie, le comptage des voisines et les opérations publiques de la grille. |
| 98–104 | Montre le drapeau d’obstacle et les opérations de la cellule. |
| 106–116 | Déclare l’état abstrait et ses implémentations vivante et morte. `{abstract}` signale une opération à redéfinir. |
| 118–125 | Déclare la règle abstraite, la règle concrète de Conway et ferme le package métier. |
| 128–130 | Montre les dépendances pointillées du lanceur vers la fenêtre, la simulation et la règle concrète. |
| 131–135 | Relie les éléments d’interface aux objets qu’ils pilotent ou consultent. Les mots `left` et `right` orientent le dessin. |
| 138 | Le losange plein indique que `Simulation` possède les deux objets de type `Grille`. Le libellé donne leurs noms. |
| 139 | La flèche indique une référence vers une seule règle abstraite par simulation. |
| 140–142 | Relie la simulation à ses énumérations et la grille au contrat de calcul. |
| 143 | Le losange plein et `1..*` indiquent qu’une grille contient au moins une cellule. |
| 144 | Représente le pointeur d’état de la cellule, avec un état associé dans les usages du modèle. |
| 146–148 | Les triangles pointent vers les classes de base. Les états concret vivant et mort héritent de `EtatCellule` et `RegleConway` hérite de `RegleEvolution`. |
| 149 | Ferme le diagramme. |

[Source du diagramme de classes](uml/classes.puml) · [Rendu](uml/classes.svg)

### docs/uml/activite.puml

| Lignes | Explication |
| --- | --- |
| 1–9 | Ouvre le diagramme et initialise le style commun. |
| 10–16 | Règle les titres des partitions et l’apparence des notes. |
| 17–26 | Donne les couleurs des activités, losanges de décision, points de départ et points d’arrivée. |
| 28–33 | Nomme le diagramme, dessine un départ, décrit la lecture des options et décide si le jeu doit se lancer. Une action PlantUML se note `:action;`. |
| 36–40 | Ouvre le chemin graphique quand le mode le demande, puis entre dans la boucle de la fenêtre. |
| 41–48 | Traite la file d’événements et attache une note à droite. Les barres verticales organisent les commandes en tableau dans la note. |
| 50–54 | Vérifie la fermeture et les trois conditions du pas automatique, état en cours, pause levée et délai écoulé. `\n` coupe les textes longs sur plusieurs lignes. |
| 55–59 | Affiche le résultat courant et explique le maintien de la grille finale dans la fenêtre. |
| 60–65 | Ferme les décisions et la boucle graphique. La branche continue après fermeture de la fenêtre. |
| 68–74 | Ouvre le chemin console quand le mode le demande. Chaque tour attend, avance, écrit et affiche. La condition est réévaluée après chaque pas. |
| 75–78 | Ferme la partition et termine le chemin de lancement normal. |
| 79–83 | Dessine le chemin d’aide ou d’erreur jusqu’au second nœud final et ferme le diagramme. |

[Source du diagramme d’activité](uml/activite.puml) · [Rendu](uml/activite.svg)

### docs/uml/sequence.puml

| Lignes | Explication |
| --- | --- |
| 1–9 | Ouvre le document et fixe son style général. |
| 10–22 | Règle l’apparence des notes, des participants, des lignes de vie, des activations et des cadres de fragments. |
| 24–25 | Donne le titre et masque les cartouches répétés en bas des lignes de vie. |
| 28–33 | Déclare les six participants. Le nom après `as` identifie chacun dans les messages suivants. Le premier représente l’appelant du pas selon le mode. |
| 35–40 | Dessine `avancer()`, active la simulation, puis dessine `evoluer` si la simulation est en cours. Le fragment `opt` représente un bloc conditionnel. |
| 43–47 | Regroupe le calcul de la prochaine grille, ajoute une note sur la lecture de la grille courante et commence une boucle par cellule. |
| 48–51 | La grille demande l’état courant et la propriété d’obstacle. La cellule délègue la consultation de vie à son objet d’état. Une flèche `-->` représente un retour. |
| 53–56 | Dans le premier cas du fragment `alt`, la grille compte les voisines et reçoit la décision de la règle pour une case modifiable. |
| 57–61 | Dans le cas obstacle, conserve la valeur courante. Les deux chemins se rejoignent pour stocker le résultat et détecter un changement. |
| 64–66 | La deuxième boucle affecte à chaque cellule l’état attendu. |
| 69–71 | Rend `aChange` à la simulation, termine l’activation de la grille et montre la mise à jour du compteur et du statut. |
| 72–76 | La note détaille les statuts possibles. Une grille stable est choisie en premier, puis la limite, puis la poursuite. |
| 77–80 | Ferme le bloc conditionnel, retourne à l’appelant, termine l’activation de la simulation et ferme le diagramme. |

[Source du diagramme de séquence](uml/sequence.puml) · [Rendu](uml/sequence.svg)
