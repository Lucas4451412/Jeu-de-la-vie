# Lecture annotée du code du Jeu de la vie

Les numéros correspondent aux fichiers du projet actuellement ouverts dans VS Code. Ouvre le fichier indiqué, puis utilise `Ctrl+G` pour aller à la ligne voulue. Les repères couvrent les ajouts de la refonte du lancement, du moteur, de l’interface, de la compilation, des tests et des diagrammes.

## Conventions de lecture

- Un `#include` rend des déclarations disponibles dans le fichier compilé. `#pragma once` demande de traiter le contenu d’un en-tête une seule fois par unité de traduction.
- Une déclaration comme `class Grille;` annonce le nom d’une classe. Elle suffit pour déclarer une référence ou un pointeur vers ce type. Un membre stocké par valeur nécessite la définition complète de la classe.
- Une signature dans un `.h` indique le nom, les paramètres et le type de retour. Le préfixe `NomDeClasse::` relie le corps de la méthode dans le `.cpp` à cette déclaration.
- `T&` désigne une référence vers un objet existant. `const T&` donne un accès en lecture via cette référence. Le `const` placé à la fin d’une signature demande au compilateur de traiter l’objet courant comme constant pendant l’appel.
- `public` rend les opérations accessibles aux appelants. `private` les réserve à l’implémentation de la classe et à ses amis éventuels.
- Dans une décision, `!` inverse un booléen, `&&` demande que les deux conditions soient vraies et `||` demande qu’au moins une le soit. L’évaluation s’arrête quand le résultat est déjà connu. `condition ? a : b` sélectionne `a` ou `b`.
- Les accolades délimitent les blocs et la durée de vie des variables locales. Les lignes vides séparent les groupes d’instructions. Les repères associent les lignes d’une signature ou d’une même expression sur plusieurs lignes.

## Du point d’entrée au mode choisi

### src/main.cpp

| Ligne | Explication |
| --- | --- |
| 1 | Charge la déclaration de `LancerJeu`. |
| 3 | Déclare le point d’entrée de l’application. `argc` compte les arguments, y compris le nom du programme. `argv` contient les chaînes correspondantes. |
| 4 | Construit un objet `LancerJeu` local pour cette exécution. |
| 5 | Transmet les arguments à `executer`. La valeur retournée par le lanceur devient le code de sortie de l’application. |
| 6 | Termine le corps de `main`. L’objet local `jeu` est détruit au retour de la fonction. |

[Ouvrir main.cpp](../src/main.cpp)

### include/Lancement_mode.h

| Lignes | Explication |
| --- | --- |
| 1 et 3 | Protège l’en-tête et inclut le type `std::string`, utilisé pour stocker les textes des options. |
| 5 | Annonce `Grille` pour la référence constante de la ligne 25. |
| 7–9 | Déclare la classe et son point d’entrée public `executer` avec les arguments du programme. Le résultat est un entier pour le code de sortie. |
| 11 | Définit la valeur de 50 commune aux modes. `static` l’associe à la classe et `constexpr` en fait une constante utilisable dès la compilation. |
| 12–13 | Déclare les deux modes. Chaque méthode lit un chemin fourni par référence constante et accepte une limite. L’argument par défaut est utilisé quand l’appelant fournit seulement le fichier. |
| 15–21 | Déclare la structure privée `Options`. Les lignes 17 à 20 initialisent respectivement le mode, le fichier, la limite et la demande d’aide. Construire `Options` initialise directement ces quatre valeurs. |
| 23 | Déclare l’analyse des arguments. Le résultat est une structure `Options` complète. |
| 24 | Déclare la méthode qui écrit l’aide dans le terminal. |
| 25 | Déclare le calcul du nombre de tâches en fonction des dimensions. Ces trois méthodes sont `static` car leur travail dépend de leurs paramètres et des valeurs de la classe, sans état propre à un objet lanceur. |

[Ouvrir Lancement_mode.h](../include/Lancement_mode.h)

### src/Lancement_mode.cpp

| Lignes | Explication |
| --- | --- |
| 1 | Inclut son propre en-tête pour que le compilateur vérifie la correspondance entre déclarations et définitions. |
| 3–6 | `<algorithm>` fournit `std::clamp`, `<charconv>` fournit `std::from_chars`, `<chrono>` fournit les durées du mode console et `<cstddef>` fournit `std::size_t` pour le calcul du nombre de cases. |
| 7–12 | `<exception>` donne le type intercepté lors du lancement. `<iostream>` donne les flux de sortie. `<stdexcept>` donne `std::invalid_argument`. `<string_view>` donne une vue sur la mémoire d’un argument. `<thread>` donne la capacité matérielle et la mise en attente. `<utility>` donne `std::move`. |
| 14–17 | Ajoute les déclarations concrètes de la fenêtre, de la règle de Conway, de la simulation et des fonctions de lecture, d’écriture et d’affichage de la grille. |

#### Lignes 19 à 37, exécution et traitement des erreurs

| Lignes | Explication |
| --- | --- |
| 19–21 | Définit `executer`. Le bloc `try` commence avant la lecture des options afin de traiter aussi les erreurs d’arguments. `const Options` stocke les valeurs choisies pour cette exécution. |
| 22–25 | Si `aide` vaut vrai, écrit l’aide puis retourne le code de succès `0`. |
| 26–28 | Lance le graphique avec le chemin et la limite pour `graphique` ou `tous`. L’appel reste actif tant que la fenêtre est ouverte. |
| 29–31 | Lance ensuite la console pour `console` ou `tous`. Les deux `if` sont indépendants, donc `tous` passe dans les deux blocs. |
| 32–35 | Intercepte par référence constante les exceptions standard. `what()` expose le message, `std::cerr` l’écrit sur la sortie d’erreur et `return 1` signale l’échec au terminal. |
| 36 | Retourne `0` quand les modes demandés se sont terminés normalement. |

#### Lignes 39 à 78, lecture des options

| Lignes | Explication |
| --- | --- |
| 39–43 | `LancerJeu::Options` est le type imbriqué retourné. La variable reçoit les valeurs par défaut de l’en-tête. Avec seulement le nom du programme, le retour conserve ces valeurs. |
| 45 | Place une vue sur `argv[1]`. Elle connaît l’adresse et la longueur de l’argument. Le test précédent garantit que cet élément existe. |
| 46–49 | Reconnaît les deux orthographes de l’aide, active le drapeau et retourne le résultat. |
| 50–53 | Vérifie que le premier argument est un des trois modes. Une valeur inconnue déclenche l’exception. Un mode valide est copié dans `options.mode`. |
| 55–56 | Deux indicateurs mémorisent la présence d’un fichier et d’une limite pour détecter les répétitions. |
| 57–58 | Parcourt les arguments après le mode. À chaque passage, `argument` désigne la chaîne courante. |
| 59–62 | Reconnaît `--iterations`. Le test vérifie que cette option arrive une seule fois et qu’un argument suivant existe. |
| 63 | `++i` passe immédiatement à la valeur de l’option. La prochaine incrémentation du `for` mènera à l’argument situé après cette valeur. |
| 64–65 | Calcule l’adresse juste après le dernier caractère de la valeur. `from_chars` lit la plage située entre son début et cette adresse et tente de remplir `options.limite`. |
| 66–68 | Vérifie le code d’erreur de conversion, la consommation de toute la chaîne et le signe de l’entier. Par exemple, `12abc` échoue parce que le pointeur d’arrêt est sur `a`. Un entier hors plage déclenche également une erreur. |
| 69 | Mémorise l’option de limite acceptée. |
| 70–74 | Pour un argument de fichier, signale une répétition ou copie le chemin et pose le drapeau `fichierFourni`. |
| 76–78 | Une fois les arguments consommés, renvoie les valeurs retenues au lanceur. |

#### Lignes 80 à 133, préparation des deux modes

| Lignes | Explication |
| --- | --- |
| 80–85 | Écrit la syntaxe, les valeurs par défaut et les variables Make. L’opérateur `<<` enchaîne les chaînes, le nombre de générations et les sauts de ligne `\n`. |
| 87–88 | Reçoit la grille par référence constante. Convertit la largeur en `std::size_t` avant de multiplier, donc le produit est calculé dans le type unsigned prévu pour les tailles de mémoire. |
| 89–92 | Sous 16 384 cases, demande une seule tâche. Ce seuil évite des frais de lancement de threads quand le travail est court. |
| 93 | `hardware_concurrency` donne une indication de la capacité de la machine. `std::clamp` borne cette valeur entre 1 et 8, y compris si la machine retourne zéro par manque d’information. Le suffixe `u` donne des bornes de type unsigned. |
| 96–98 | Pour le graphique, charge la grille depuis le fichier et crée la règle de Conway. |
| 99 | Calcule le nombre de travailleurs tant que `grille` contient encore les données d’entrée. |
| 100 | Construit la simulation. `std::move` rend possible le déplacement du contenu de la grille vers le paramètre du constructeur. La règle reste un objet local vivant pendant toute la simulation. |
| 101–102 | Construit la classe d’interface et lance sa fenêtre avec la simulation par référence. La fenêtre agit sur ce même objet et son appel se termine à la fermeture. |
| 105–112 | Pour la console, fixe l’attente à 500 ms, relit le fichier et active le tore sur cette nouvelle grille. En mode `tous`, cette lecture repart du fichier fourni. |
| 114–117 | Instancie la même règle et une nouvelle simulation avec la même procédure de sélection des tâches. |
| 119–122 | Tant que la simulation est `EnCours`, attend puis demande exactement un pas. La décision de fin est prise dans `Simulation`. |
| 124–125 | Écrit le résultat de ce pas. L’appel actuel transmet le chemin d’entrée à `ecrireGrille`. Le travail de groupe sur l’export `_out` porte sur cette partie. |
| 127–128 | Émet les séquences ANSI déjà utilisées dans la console. La première demande d’effacer l’affichage et la seconde replace le curseur en haut à gauche. |
| 130–131 | Affiche le numéro réel issu de `Simulation` et transmet une référence constante à sa grille pour l’affichage. |

[Ouvrir Lancement_mode.cpp](../src/Lancement_mode.cpp)

## La simulation et ses commandes

### include/Simulation.h

| Lignes | Explication |
| --- | --- |
| 1, 3 et 5 | Protège l’en-tête, inclut `Grille.h` pour les deux objets grilles et annonce `RegleEvolution` pour la référence du moteur. |
| 7–10 | Introduit `Simulation` et les énumérations typées. `Etat` représente les trois états de calcul. `Motif` décrit les trois choix de construction. Les valeurs sont qualifiées par leur type, par exemple `Simulation::Etat::Stable`. |
| 12–13 | Le constructeur reçoit la grille par valeur pour en obtenir une version à lui, garde une référence constante vers la règle, reçoit une limite et propose un travailleur par défaut. |
| 15–16 | Déclare les opérations d’avancement et de redémarrage. `void` indique que l’effet se lit dans l’état de la simulation. |
| 17 | Rend la grille courante consultable par référence constante. Les vues peuvent lire son contenu directement par cette interface. |
| 18, 19 et 20 | Donne respectivement le nombre de générations réalisé, le maximum autorisé et l’état métier courant. Le `const` final fait de ces méthodes des consultations. |
| 22–25 | Déclare les commandes de modification. La pose et les clics renvoient un booléen qui indique si la demande a été acceptée. La topologie se bascule directement pour toute grille valide. |
| 27–28 | Place la méthode de recalcul de l’état parmi les détails privés de la simulation. |
| 30–31 | Stocke par valeur la grille de départ et la grille sur laquelle les actions sont effectuées. |
| 32–34 | Conserve la règle par référence et fixe le nombre de générations et de travailleurs pour cette instance. LancerJeu maintient la règle en vie pendant l’utilisation de cette référence. |
| 35–36 | Commence le compteur à zéro et donne un état initial que le corps du constructeur ajuste d’après la limite. |

[Ouvrir Simulation.h](../include/Simulation.h)

### src/Simulation.cpp

| Lignes | Explication |
| --- | --- |
| 1 et 3–5 | Inclut son contrat, les exceptions standard, la vue de chaînes des motifs et `std::move` pour les transferts de grilles. |
| 7–10 | Définit le constructeur. Après le caractère deux-points démarre la liste d’initialisation des membres. `grilleInitiale(grille)` copie d’abord le contenu reçu. `grilleCourante(std::move(grille))` déplace ensuite le contenu des vecteurs reçus. Les membres sont initialisés dans l’ordre de leur déclaration dans la classe. Les trois autres initialisations relient la règle et stockent la limite et le nombre de travailleurs. |
| 11–13 | Une limite négative est invalide et lève `std::invalid_argument`. |
| 14 | Initialise le statut réel depuis le compteur et la limite. Zéro génération disponible signifie déjà `LimiteAtteinte`. |

#### Lignes 17 à 53, progression et consultations

| Lignes | Explication |
| --- | --- |
| 17–20 | Un appel à `avancer` commence par tester si un pas est possible. Un état de fin fait revenir l’appel immédiatement. |
| 22 | Demande à `Grille::evoluer` de construire et d’appliquer une nouvelle génération avec la règle et les travailleurs configurés. `aChange` représente la différence avec la génération précédente. Une exception à ce stade quitte le bloc avant l’incrémentation. |
| 23 | Ajoute un pas au compteur après le calcul réussi. Le pas qui constate une grille stable est donc compté. |
| 24–27 | Une absence de changement fixe l’état à `Stable` et termine l’appel. Ce bloc a priorité si ce pas atteint aussi la limite. |
| 28 | Pour une grille qui a changé, compare le compteur à la limite afin de décider si on peut continuer. |
| 31–32 | Le redémarrage recrée une grille de travail en copiant l’état initial gardé depuis le lancement. |
| 33 | Lit le mode torique sur l’ancienne grille courante et le réapplique à la nouvelle. |
| 34–36 | Déplace la nouvelle grille dans le membre de travail, remet le compteur à zéro et recalcule le statut d’après la limite. |
| 39–41 | Retourne une référence constante sur la grille stockée. Cette référence désigne le membre de la simulation vivante. |
| 43–45 | Retourne par valeur le nombre de générations déjà effectuées. |
| 47–49 | Retourne par valeur la limite choisie. |
| 51–53 | Retourne par valeur l’élément de l’énumération qui décrit la situation actuelle. |

Un clignotant de période deux revient à sa forme initiale après deux pas. Le moteur compare des générations consécutives, donc ce retour périodique ne déclenche pas l’état `Stable`. Un bloc fixe est détecté dès son premier pas.

#### Lignes 55 à 80, modification d’une case et du tore

| Lignes | Explication |
| --- | --- |
| 55–58 | `basculerCellule` refuse une position en dehors de la grille avant l’accès à la cellule. |
| 59 | Lit le booléen de vie actuel. |
| 60–62 | Demande la valeur opposée via `!vivante`. La méthode de grille échoue notamment si la case est figée, et le refus remonte à l’appelant. |
| 63–65 | En cas de réussite, réévalue la possibilité de calculer un prochain pas et retourne `true`. Une grille précédemment stable peut reprendre à son numéro courant s’il reste des générations. |
| 67–70 | `basculerObstacle` valide aussi la position avant l’accès. |
| 71–72 | Lit le drapeau de gel et transmet son opposé. Le moteur conserve la valeur vivante ou morte lors de cette opération. |
| 73–75 | Actualise le statut et signale la réussite. |
| 77–80 | `basculerModeTorique` inverse le mode de raccordement des bords. Une nouvelle topologie peut changer le résultat de l’évolution, donc l’état de la simulation est réévalué. |

#### Lignes 82 à 131, construction de motifs et reprise

| Lignes | Explication |
| --- | --- |
| 82–88 | Reçoit un type de motif et son coin supérieur gauche. La structure locale décrit les cases, le nombre de lignes et le nombre de colonnes. `forme` recevra l’une des trois descriptions. |
| 89–101 | Le `switch` affecte la description du planeur, du clignotant ou du bloc. Les `break` rejoignent la validation commune. Le cas `default` renvoie un refus pour une valeur inattendue. |
| 90–92 | Le planeur est un motif 3 × 3. La chaîne se lit par lignes `010`, `001`, puis `111`. |
| 93–95 | Le clignotant est horizontal, une ligne et trois colonnes vivantes. |
| 96–98 | Le bloc remplit les quatre positions d’un carré 2 × 2. |
| 103–106 | Vérifie que le coin est à l’intérieur et laisse assez d’espace pour la largeur et la hauteur du motif. La dernière ligne d’ancrage possible est `hauteurGrille - hauteurMotif`. |
| 108–112 | Premier parcours imbriqué sur les coordonnées locales `i` et `j`. `i * forme.largeur + j` localise le caractère de cette case dans la chaîne. `ligne + i` et `colonne + j` donnent ses coordonnées dans le plateau. |
| 111–116 | Teste les obstacles sur les positions ciblées par un `1`. Si une de ces cases est figée, le retour se produit avant toute écriture. |
| 118–124 | Le deuxième parcours applique les changements validés. Chaque case dont le caractère est `1` devient vivante. |
| 125–127 | Relance si la limite le permet et confirme la pose. La séparation entre validation et écriture garantit une pose complète ou un refus complet. |
| 129–131 | `reactiverSiPossible` sélectionne `EnCours` quand le compteur est strictement inférieur au maximum. À partir de ce maximum, il sélectionne `LimiteAtteinte`. La pause est gérée séparément par la fenêtre. |

Par exemple, poser le planeur en ligne 4, colonne 5 place son premier `1` à la colonne 6 de la ligne 4. Le dernier `1` se trouve ligne 6, colonne 7. Les coordonnées C++ commencent à zéro.

[Ouvrir Simulation.cpp](../src/Simulation.cpp)

## Les cellules, la grille et les règles

### La structure d’une cellule dans `Cellule.h`

- `#pragma once` évite de traiter deux fois le même en-tête pour un fichier source en cours de compilation. Cela permet notamment d’inclure `Cellule.h` directement puis par l’intermédiaire de `Grille.h`. [L1](../include/Cellule.h#L1)
- `EtatCellule` est la classe abstraite déjà utilisée pour représenter la vie d’une case. La méthode virtuelle pure `estVivante()` fournit le contrat que `EtatVivante` et `EtatMorte` implémentent. L’attribut `etat` contient l’adresse de l’objet d’état courant. La cellule peut donc passer d’un état à l’autre en changeant cette adresse. Un objet d’état fourni par l’appelant doit rester en vie tant que son adresse est utilisée. [L4–11](../include/Cellule.h#L4-L11) · [L18–19](../include/Cellule.h#L18-L19) · [L40–52](../include/Cellule.h#L40-L52)
- `friend class Grille` donne à `Grille` accès aux membres privés de `Cellule`. La grille s’en sert pour appeler `definirVie` depuis une commande d’édition et lors de l’application d’une génération. [L16](../include/Cellule.h#L16)
- `bool obstacle = false` crée chaque cellule avec un état modifiable. Le drapeau est indépendant de la vie et permet de représenter un obstacle vivant ou mort. [L20](../include/Cellule.h#L20)
- `definirVie(bool vivante)` reste privée. Elle traduit un booléen en l’un des deux états partagés. [L22](../include/Cellule.h#L22)
- Le commentaire de `definirEtat` précise que l’affectation du pointeur dépend du droit de modifier la case. La signature de cette méthode accepte toujours un pointeur vers `EtatCellule`. [L29–30](../include/Cellule.h#L29-L30)
- `estObstacle() const` permet de lire le drapeau. `definirObstacle(bool obstacle)` permet de figer la cellule en demandant `true` ou de la libérer en demandant `false`. [L32–35](../include/Cellule.h#L32-L35)

### Les changements d’état et le gel dans `Cellule.cpp`

- Le constructeur appelle `definirVie(false)` pour placer une nouvelle cellule dans l’état mort. Il utilise ainsi le même chemin que les changements de vie qui suivent. [L3–5](../src/Cellule.cpp#L3-L5)
- La lecture préexistante `etat->estVivante()` appelle la méthode virtuelle sur l’objet pointé. Les implémentations concrètes renvoient `true` pour `EtatVivante` et `false` pour `EtatMorte`. [L8–10](../src/Cellule.cpp#L8-L10) · [L36–42](../src/Cellule.cpp#L36-L42)
- `if (!obstacle)` autorise l’affectation `etat = nouvelEtat` quand la case est modifiable. Pour un obstacle, le pointeur garde sa valeur. [L12–16](../src/Cellule.cpp#L12-L16)
- Les deux déclarations `static` de `definirVie` créent un objet vivant et un objet mort, conservés jusqu’à la fin du programme. Toutes les cellules peuvent partager leurs adresses. Chaque cellule garde son propre pointeur et peut le réaffecter sans changer l’état des autres cellules. [L18–20](../src/Cellule.cpp#L18-L20)
- Le ternaire choisit l’adresse de `etatVivant` si `vivante` vaut `true` et celle de `etatMort` dans l’autre cas. Le `static_cast<EtatCellule*>` présente l’adresse de `etatVivant` sous le type du pointeur de la classe de base. L’adresse choisie est transmise à `definirEtat`, qui applique la protection de l’obstacle. [L21–22](../src/Cellule.cpp#L21-L22)
- `estObstacle() const` retourne la valeur du membre `obstacle`. Le mot-clé `const` permet cet appel à partir d’une cellule obtenue en lecture seule. [L24–26](../src/Cellule.cpp#L24-L26)
- Dans `definirObstacle`, le paramètre `obstacle` est la valeur demandée et `this->obstacle` est la valeur actuelle du membre. `obstacle && !this->obstacle` entre dans le bloc lors du passage d’une case modifiable à un obstacle. [L28–29](../src/Cellule.cpp#L28-L29)
- `definirVie(estVivante())` lit l’état courant et l’enregistre avec l’un des objets partagés. La valeur est ainsi figée même si l’objet d’état personnalisé fourni auparavant par l’appelant peut évoluer. [L30–32](../src/Cellule.cpp#L30-L32)
- `this->obstacle = obstacle` pose le drapeau après la mémorisation. Cet ordre permet à `definirEtat` d’affecter le pointeur pendant le gel. Quand le paramètre vaut `false`, le drapeau est retiré et la valeur de vie reste celle mémorisée. [L33–34](../src/Cellule.cpp#L33-L34)

### Les méthodes publiques de `Grille.h`

- `estTorique() const` permet de consulter la topologie. Elle complète `activerModeTorique`, qui la modifie. [L29–30](../include/Grille.h#L29-L30)
- `positionValide` passe dans la partie publique. `Simulation` peut utiliser la même vérification des coordonnées que la grille. [L35–36](../include/Grille.h#L35-L36)
- `definirEtatCellule` reçoit un pointeur d’état et `definirVie` reçoit directement la valeur vivante ou morte. Leur résultat indique si la demande a pu être appliquée à une case modifiable. [L41–43](../include/Grille.h#L41-L43)
- `definirObstacle` sélectionne une case par ligne et colonne et fixe son drapeau. La vie de la case est conservée. [L45–46](../include/Grille.h#L45-L46)
- `evoluer` renvoie `true` si au moins une cellule change de vie. `nombreTravailleurs = 1` garde un appel séquentiel quand on transmet seulement la règle. Zéro et un sélectionnent le même chemin. Avec plusieurs tâches, les méthodes de lecture des états personnalisés doivent accepter les appels simultanés. [L48–51](../include/Grille.h#L48-L51)

### La topologie et les modifications dans `Grille.cpp`

- `<algorithm>` déclare `std::min`, utilisé pour borner le nombre de tâches. `<future>` donne accès à `std::async` et `std::future`. [L3–4](../src/Grille.cpp#L3-L4)
- `estTorique` retourne le booléen `torique` enregistré par `activerModeTorique`. [L19–25](../src/Grille.cpp#L19-L25)
- La vérification préexistante `positionValide` accepte la ligne de zéro à `hauteur - 1` et la colonne de zéro à `largeur - 1`. Elle sert avant tout accès à la grille dans les nouvelles commandes. `getCellule` l’utilise aussi avant de renvoyer une référence constante. [L27–35](../src/Grille.cpp#L27-L35) · [L108–115](../src/Grille.cpp#L108-L115)
- Le comptage préexistant calcule les coordonnées autour de la case. En mode torique, le modulo relie les bords opposés. Sur un axe d’une seule case, les deux directions de cet axe deviennent invalides. Sur un axe de deux cases, une seule direction est gardée pour éviter de compter deux fois la même voisine. Une grille torique de 1 × 1 a donc zéro voisine par case et une grille de 2 × 2 en a trois. [L37–65](../src/Grille.cpp#L37-L65)
- Le comptage ajoute `estVivante()` pour chaque coordonnée valide. Une valeur vraie ajoute un et une valeur fausse ajoute zéro, ce qui inclut les obstacles vivants dans le voisinage. [L67–97](../src/Grille.cpp#L67-L97)
- `definirEtatCellule` ajoute le test `estObstacle()` aux refus hors grille et pointeur nul. `||` s’arrête à la première condition vraie. L’accès à `cellules[ligne][colonne]` se fait donc après la validation des coordonnées. [L119–122](../src/Grille.cpp#L119-L122)
- Le chemin de succès de `definirEtatCellule` transmet le pointeur reçu à la cellule puis renvoie `true`. [L124–126](../src/Grille.cpp#L124-L126)
- Dans `definirVie`, la garde renvoie `false` pour une position invalide ou un obstacle. [L128–131](../src/Grille.cpp#L128-L131)
- Quand la position est valide et la case modifiable, la grille appelle la méthode privée `Cellule::definirVie` avec le booléen reçu puis renvoie `true`. [L133–135](../src/Grille.cpp#L133-L135)
- `definirObstacle` renvoie `false` pour une position hors grille. [L137–140](../src/Grille.cpp#L137-L140)
- Pour toute case valide, la grille transmet le drapeau demandé à `Cellule::definirObstacle` et renvoie `true`. Cette opération permet de libérer une case déjà figée. [L142–144](../src/Grille.cpp#L142-L144)

### Le calcul d’une génération dans `Grille.cpp`

- La signature de `evoluer` reçoit la règle par référence constante. La grille reçoit séparément le nombre de travailleurs demandé. L’appel virtuel sélectionnera l’implémentation du type concret de la règle. [L146](../src/Grille.cpp#L146)
- `etatsSuivants` contient `hauteur` vecteurs de `largeur` booléens, initialement à `false`. Les résultats y sont écrits pendant que `cellules` représente encore la génération de départ. `std::vector<bool>` peut stocker plusieurs booléens dans le même mot mémoire. Le découpage par lignes entières donne à chaque tâche ses propres vecteurs de ligne et évite des écritures concurrentes dans les bits d’un même mot. [L147–149](../src/Grille.cpp#L147-L149)
- La lambda `calculerLignes` capture le pointeur `this` par valeur pour lire les cellules et appeler le comptage. Elle capture `regle` par référence pour appliquer le même objet règle et `etatsSuivants` par référence pour remplir le même tableau de résultats. Elle reçoit les bornes de la tranche en arguments. [L151–152](../src/Grille.cpp#L151-L152)
- `changement` commence à `false` dans chaque appel de la lambda. Les deux boucles parcourent les lignes de `debut` inclus à `fin` exclu et toutes les colonnes de ces lignes. [L153–155](../src/Grille.cpp#L153-L155)
- La référence constante `cellule` désigne la case courante. L’appel à `estVivante()` donne sa valeur avant l’évolution. [L156–157](../src/Grille.cpp#L156-L157)
- Le ternaire reprend `vivante` pour un obstacle. Pour une case modifiable, il compte les voisines vivantes et passe l’état courant et ce nombre à `determinerEtatSuivant`. Seule la branche sélectionnée est évaluée. [L158–160](../src/Grille.cpp#L158-L160)
- La case correspondante du tableau temporaire reçoit `vivanteEnsuite`. Le `||` conserve un éventuel changement déjà repéré et la comparaison `vivanteEnsuite != vivante` détecte un changement à cette case. Le `return` donne le résultat pour toute la tranche. [L162–167](../src/Grille.cpp#L162-L167)
- `std::min` retient le plus petit nombre entre les travailleurs demandés et la hauteur, afin de distribuer au moins une ligne par tâche lorsqu’il y a plusieurs tâches. La hauteur positive est convertie en `unsigned int` pour la comparaison. Le minimum est ensuite converti en `int`, dans les limites de la hauteur. [L169–171](../src/Grille.cpp#L169-L171)
- `aChange` démarre à `false`. Avec zéro ou une tâche, `calculerLignes(0, hauteur)` calcule toutes les lignes dans le fil appelant et fournit directement le résultat global. [L172–175](../src/Grille.cpp#L172-L175)
- Dans le chemin parallèle, `calculs` contiendra un `std::future<bool>` par tâche. `reserve(nombreTaches)` réserve de la place avant d’ajouter ces objets. [L176–177](../src/Grille.cpp#L176-L177)
- La division entière `hauteur / nombreTaches` donne le nombre de lignes de base. Le modulo `hauteur % nombreTaches` donne le nombre de lignes supplémentaires à répartir. [L178–179](../src/Grille.cpp#L178-L179)
- `debut` vaut zéro pour la première tranche. La boucle construit autant de tranches que de tâches. La borne `fin` ajoute les lignes de base à `debut`. Le booléen `tache < lignesRestantes` ajoute un s’il est vrai et zéro autrement. Pour sept lignes et trois tâches, les tranches sont `[0, 3[`, `[3, 5[` et `[5, 7[`. [L180–182](../src/Grille.cpp#L180-L182)
- `std::async(std::launch::async, calculerLignes, debut, fin)` lance le calcul dans un fil d’exécution distinct, avec une copie des deux bornes. `push_back` conserve l’objet `future` qui donnera le résultat de la tranche. [L183](../src/Grille.cpp#L183)
- `debut = fin` réutilise la borne exclue pour ouvrir la tranche suivante. Les tranches couvrent ainsi toutes les lignes sans doublon. [L184–185](../src/Grille.cpp#L184-L185)
- La boucle parcourt les objets `future` par référence. Chaque `get()` attend le résultat de sa tâche et transmet une éventuelle exception. Si une tâche échoue, la destruction des autres objets `future` issus de `std::launch::async` attend la fin des tâches correspondantes lors de la sortie du bloc. Le tableau temporaire reste disponible durant cette attente et la grille conserve sa génération de départ. [L187–189](../src/Grille.cpp#L187-L189)
- `aChange = aChange || changement` combine les résultats des tranches. L’appel à `get()` a lieu avant ce `||`, donc toutes les tâches sont attendues lorsque le calcul aboutit, même après avoir trouvé un changement. [L189–192](../src/Grille.cpp#L189-L192)
- Une fois les calculs terminés, les deux boucles parcourent à nouveau la grille. Chaque résultat est transmis à `Cellule::definirVie`, qui applique l’état partagé correspondant en respectant le drapeau d’obstacle. Cette seconde phase garantit que toutes les voisines ont été lues dans la même génération. [L194–198](../src/Grille.cpp#L194-L198)
- `return aChange` transmet le résultat global. `Simulation` s’en sert pour reconnaître une grille stable quand le résultat vaut `false`. [L200–201](../src/Grille.cpp#L200-L201)

### Le contrat dans `RegleEvolution.h`

- `#pragma once` protège l’en-tête lors d’inclusions répétées. [L1](../include/RegleEvolution.h#L1)
- Le commentaire ajouté précise qu’une règle employée en parallèle doit accepter plusieurs appels simultanés sur le même objet. La méthode virtuelle pure préexistante reçoit la vie de la case et le nombre de voisines vivantes. Son booléen de retour donne la vie à la génération suivante. [L6–8](../include/RegleEvolution.h#L6-L8)
- `RegleConway` redéfinit cette méthode. Son implémentation existante renvoie `true` pour une cellule qui a trois voisines vivantes ou pour une cellule déjà vivante qui en a deux. Chaque appel dépend uniquement des deux paramètres, ce qui permet d’utiliser la règle en parallèle. [L13–17](../include/RegleEvolution.h#L13-L17) · [RegleEvolution.cpp, L3–17](../src/RegleEvolution.cpp#L3-L17)

À l’oral, suivre une case du clignotant de sa lecture dans `cellules` à son écriture dans `etatsSuivants`, puis montrer `get()` avant la boucle d’application. Pour expliquer les obstacles, montrer une cellule vivante figée qui contribue encore à une naissance. [Calcul de la tranche](../src/Grille.cpp#L151-L167) · [Attente et application](../src/Grille.cpp#L187-L198)

## L’interface graphique

`LancerJeu::lancerGraphique` transmet la `Simulation` à `Graphique::lancer`. La simulation possède la grille et calcule ses générations. `Graphique` traite les événements et règle la cadence, `VueGrille` dessine les cellules et `PanneauCommandes` affiche les informations et les raccourcis.

### [Disposition_graphique.h](../Graphique/Disposition_graphique.h)

| Lignes | Explication |
| --- | --- |
| 1–4 | `#pragma once` protège l’en-tête contre les inclusions répétées dans un même fichier compilé. Les en-têtes SFML donnent accès à `sf::Color` et `sf::FloatRect`. |
| 6–9 | L’espace de noms `Disposition` donne un nom commun aux constantes d’affichage. `largeur` et `hauteur` définissent un repère de 976 × 650 unités. `constexpr` rend ces deux valeurs utilisables à la compilation. Les variables `inline` de C++17 peuvent être définies dans cet en-tête partagé par plusieurs fichiers source. |
| 10–11 | Chaque `sf::FloatRect` reçoit dans l’ordre la gauche, le haut, la largeur et la hauteur. La carte de grille commence en (24, 110) et mesure 544 × 468. La carte des commandes commence en (592, 24) et mesure 360 × 602. |
| 13–15 | `fond` colore l’arrière-plan général en bordeaux (70, 23, 40). `carte` est le bordeaux sombre des deux cartes (48, 26, 36). `plateau` est le fond plus foncé sur lequel apparaissent les cases (31, 16, 24). Les trois nombres d’une `sf::Color` codent le rouge, le vert et le bleu. |
| 16–18 | `bordure` (115, 69, 88) délimite les cartes et les touches et colore les séparateurs du panneau. `traitGrille` (78, 47, 60) dessine le quadrillage, le contour du plateau et le fond de la barre de progression. `touche` (80, 43, 58) remplit le pavé derrière une touche. |
| 19–21 | `texte` est le ton clair des titres, du compteur, des commandes actives et du cadre de survol (250, 236, 242). `secondaire` est le rose atténué des informations secondaires et des commandes indisponibles (218, 183, 197). `vivante` est le crème des cellules vivantes libres et la couleur d’accent par défaut du statut et de la progression (232, 220, 202). |
| 22–25 | `obstacleVivant` donne l’ambre (250, 191, 110) aux obstacles vivants, aux messages et à l’accent pendant la pause. `obstacleMort` donne le violet (175, 154, 221) aux obstacles morts. Les deux teintes sont reprises dans la légende. |

### [Generation_graph.h](../Graphique/Generation_graph.h)

| Lignes | Explication |
| --- | --- |
| 1–3 | L’en-tête est protégé par `#pragma once` et charge `<string>` pour définir les champs et retours de type `std::wstring`. |
| 5–12 | Les déclarations anticipées de `Simulation`, `VueGrille`, `sf::Clock`, `sf::Event` et `sf::RenderWindow` suffisent pour les signatures où ces types apparaissent par référence. |
| 14–18 | `Graphique` expose `lancer` comme point d’entrée. La référence `Simulation&` donne accès à la simulation créée par l’appelant et permet de la faire avancer ou de la modifier. Les opérations auxiliaires sont privées. |
| 19 | `adapterVue` configure la vue d’une fenêtre reçue par référence. La méthode est `static` puisqu’elle utilise la fenêtre et les constantes de disposition. |
| 20–21 | `traiterEvenement` lit un événement SFML par référence constante. La fenêtre, la simulation, la vue de grille et l’horloge peuvent être modifiées au cours du traitement. |
| 22–25 | `traiterTouche` et `traiterClic` lisent la fenêtre, l’événement et la géométrie de la grille. Les deux fonctions peuvent agir sur la simulation et renvoient un booléen qui indique si la vue de grille doit être actualisée. La touche de pause utilise aussi l’horloge. |
| 26 | `titre` calcule le titre à partir de la simulation et de l’interface. La méthode et son paramètre `const` autorisent une lecture seule de ces états. |
| 28–31 | `enPause` démarre à `false`, `delaiMs` à 500 ms. `message` contient le texte temporaire destiné au panneau. `std::wstring` est le type utilisé avec les littéraux larges préfixés par `L`. |

### [Generation_graph.cpp](../Graphique/Generation_graph.cpp)

| Lignes | Explication |
| --- | --- |
| 1–5 | Le fichier inclut sa déclaration de classe, `<algorithm>` pour `std::min` et `std::max`, et les définitions SFML nécessaires à la fenêtre, aux événements, à la vue et au temps. |
| 7–10 | Les en-têtes du projet apportent les constantes de disposition, le panneau, la simulation et le dessin de la grille. |
| 12–15 | À chaque appel de `lancer`, l’interface repart hors pause avec un délai de 500 ms et efface le message précédent. |
| 17–24 | `getDesktopMode` donne les dimensions du bureau. Le programme retient le minimum entre 1, le rapport de 90 % de sa largeur sur 976 et celui de 85 % de sa hauteur sur 650. Ce facteur s’applique aux deux axes pour préserver les proportions et laisser de la place autour de la fenêtre. Les dimensions converties en entiers servent au `sf::VideoMode`, et `titre(simulation)` fournit le titre de départ. |
| 25–27 | Le rafraîchissement est plafonné à 60 images par seconde. La répétition des événements clavier est désactivée pour déclencher une seule commande par pression. `adapterVue` installe la vue logique dès la création de la fenêtre. |
| 29–35 | La construction du panneau tente de charger la police. Si elle est disponible, la grille occupe `carteGrille`. Sinon, la carte de grille est agrandie et laisse 24 unités sur chacun des quatre côtés. La vue est construite avec la grille courante et l’emplacement retenu. L’horloge commence à mesurer le temps, et `titreCourant` mémorise le titre déjà affiché. |
| 37–44 | La boucle tourne tant que la fenêtre est ouverte. `pollEvent` récupère les événements en attente un par un, et chacun passe par `traiterEvenement`. Si un événement ferme la fenêtre, le `break` quitte la boucle avant le calcul et le dessin de l’image. |
| 46–51 | Un pas automatique requiert trois conditions. L’interface doit être hors pause, la simulation doit être `EnCours` et le temps écoulé doit atteindre `sf::milliseconds(delaiMs)`. Dans ce cas, `avancer` calcule une génération, `actualiser` reconstruit les données à dessiner et `restart` fait repartir la mesure du délai. La boucle calcule au plus un pas automatique par image. |
| 53–57 | L’interface recalcule le texte du titre et le compare à la valeur mémorisée. Elle appelle `setTitle` et met à jour la copie lorsque le texte change. |
| 59–65 | `clear` prépare l’image sur le fond bordeaux. La position actuelle du pointeur en pixels de fenêtre passe par `mapPixelToCoords`, puis par `vue.dessiner` pour produire le survol. Le panneau reçoit la simulation, le nombre de vivantes fourni par la vue, le délai, la pause et le message. `display` présente l’image composée. Le dessin se poursuit tant que la fenêtre est ouverte, y compris après l’arrêt des générations. |
| 67–71 | `getSize` fournit la largeur et la hauteur réelles de la fenêtre en pixels. La méthode quitte immédiatement si l’une vaut zéro afin d’éviter un rapport ou une zone de dessin invalide. |
| 73–83 | Le rapport de la fenêtre utilise une division flottante. Il est comparé au rapport logique 976 ÷ 650. Le `viewport` initial couvre toute la fenêtre avec une largeur et une hauteur normalisées à 1. Une fenêtre trop large utilise une largeur relative `ratioContenu / ratioFenetre` et décale la zone de la moitié de l’espace horizontal libre. Pour une fenêtre plus haute, le même principe s’applique à la hauteur et au décalage vertical. Les deux rapports égaux donnent toute la surface. |
| 84–87 | `sf::View` conserve un rectangle logique de (0, 0) à (976, 650) et `setViewport` indique dans quelle fraction de la fenêtre le projeter. `setView` rend cette vue active pour les dessins et pour `mapPixelToCoords`. Par exemple, dans une fenêtre de 1 300 × 650 pixels, le contenu occupe 976 × 650 pixels, centré avec environ 162 pixels de marge à gauche et à droite. La conversion d’un clic tient compte de cet écart avant de rechercher sa case. |
| 89–98 | `traiterEvenement` reçoit les objets de la boucle graphique. `Closed` ferme la fenêtre. `Resized` recalcule le viewport avec les nouvelles dimensions. Chacun de ces deux événements termine son traitement par un retour immédiat. |
| 100–110 | `grilleModifiee` part à `false`. Pour un événement clavier ou un clic, ce drapeau reçoit le booléen renvoyé par le traitement correspondant. Un retour `true` demande de reconstruire l’affichage de la grille et de relancer l’horloge. Ce signal couvre aussi un changement de topologie ou un pas manuel qui aboutit à une grille stable. |
| 112–118 | `traiterTouche` efface le message précédent, lit l’état métier dans `enCours` et sélectionne une action avec le code de la touche. `motif` reçoit sa valeur dans une des branches 1, 2 ou 3 avant d’être utilisé. |
| 119–128 | À l’état `EnCours`, la flèche haut réduit le délai par pas de 50 ms avec un plancher de 50 ms. La flèche bas l’augmente par pas de 50 ms avec un plafond de 2 000 ms. Les deux branches renvoient `false` car le nouveau délai suffit au panneau et au titre. |
| 129–134 | Espace inverse `enPause` si la simulation est `EnCours`. L’horloge repart à zéro à la pause et à la reprise. La prochaine génération automatique attend donc l’intégralité du délai après la reprise. Le retour `false` dispense d’actualiser les données des cellules. |
| 135–140 | N calcule un seul pas lorsque `enCours` et `enPause` sont vrais. Le retour `true` déclenche la mise à jour de la vue. Dans les autres cas, N renvoie `false`. |
| 141–144 | R appelle `redemarrer`, qui restaure les cellules de la grille de départ, applique le mode de bord courant et remet le compteur à zéro. Le contrôleur remet `enPause` à `false` et renvoie `true`. |
| 145–147 | T inverse le mode torique par l’intermédiaire de la simulation. En mode torique, les bords opposés se rejoignent pour le comptage des voisines. Le retour `true` déclenche le traitement commun d’actualisation. |
| 148–162 | 1, 2 et 3 associent respectivement `Planeur`, `Clignotant` et `Bloc`, depuis la rangée numérique ou le pavé numérique. Le `break` sort du `switch` et poursuit le placement. La branche `default` renvoie `false` pour les autres touches. |
| 164–168 | Le placement lit la position actuelle du pointeur, la convertit avec la vue active et cherche la case avec `celluleAuPoint`. Une valeur facultative vide signale que le pointeur est hors du plateau. Un message indique alors où le placer, et la fonction renvoie `false`. |
| 169–174 | `placerMotif` reçoit le motif et ses indices d’ancrage dans l’ordre ligne puis colonne, soit `y` puis `x`. En cas de débordement ou de chevauchement d’un obstacle par une case vivante du motif, le panneau reçoit un message et la fonction renvoie `false`. Un placement accepté renvoie `true`. |
| 176–183 | `traiterClic` lit le bouton et les coordonnées mémorisés dans l’événement de souris. Il convertit ces pixels en coordonnées logiques, puis recherche la case. Les clics dans le panneau, les marges ou hors du plateau renvoient `false`. |
| 185–189 | Pour une case trouvée, le message précédent est effacé. Le clic droit bascule son statut d’obstacle et transmet le booléen renvoyé par `basculerObstacle`. Le moteur fige l’état vivant ou mort d’un obstacle jusqu’à sa libération. |
| 190–197 | Le clic gauche demande d’inverser l’état vivant ou mort de la case. Une bascule réussie renvoie `true`. Une case figée déclenche un message indiquant comment la libérer. Une bascule refusée et les autres boutons renvoient `false`. |
| 199–207 | `titre` choisit d’abord « Simulation terminée » si l’état du moteur diffère de `EnCours`. Avec une simulation en cours, il indique « En pause » si `enPause` vaut `true`. Dans le dernier cas, `std::to_wstring` ajoute le délai en millisecondes au titre. |

### [Vue_grille.h](../Graphique/Vue_grille.h)

| Lignes | Explication |
| --- | --- |
| 1–4 | `#pragma once` protège l’en-tête. `<cstddef>` fournit `std::size_t` pour le nombre de vivantes et `<optional>` fournit `std::optional` pour les recherches de case. |
| 6–9 | Les en-têtes SFML définissent les rectangles de coordonnées, les formes rectangulaires, les tableaux de sommets et les vecteurs à deux composantes utilisés par la classe. |
| 11–15 | Les déclarations anticipées de `Grille` et de `sf::RenderTarget` suffisent pour les références passées aux méthodes. |
| 17–19 | Le constructeur de `VueGrille` reçoit la grille à lire et l’emplacement qui lui est réservé dans le repère de la vue. |
| 21–24 | `actualiser` reconstruit le dessin à partir de la grille. `dessiner` envoie ce dessin à une cible SFML et reçoit le pointeur pour le survol. `celluleAuPoint` peut renvoyer un couple d’indices ou une valeur vide. `nombreVivantes` expose le compteur calculé lors de la dernière actualisation. |
| 26–36 | Les champs privés gardent la largeur en colonnes et la hauteur en lignes. `tailleCase` est le côté d’une case en unités logiques et `plateau` est le rectangle occupé par les cases. `carte` et `fond` sont les formes de fond. `traits` et `cellules` regroupent les sommets à dessiner. Le compteur `vivantes` démarre à zéro. |

### [Vue_grille.cpp](../Graphique/Vue_grille.cpp)

| Lignes | Explication |
| --- | --- |
| 1–8 | L’implémentation charge son en-tête, `<algorithm>` pour `std::min` et la définition de `sf::RenderTarget` pour appeler `draw`. Elle utilise aussi la palette et l’interface de lecture de `Grille`. |
| 10–12 | La liste d’initialisation fixe le nombre de colonnes et de lignes à partir de la grille. `traits` dessine des segments par paires de sommets avec `sf::Lines`. `cellules` dessine des quadrilatères par groupes de quatre sommets avec `sf::Quads`. |
| 13–17 | Le rectangle `carte` prend les dimensions et la position de l’emplacement réservé. Il est rempli en bordeaux sombre et reçoit un contour d’une unité logique. |
| 19–23 | Le calcul réserve 18 unités de chaque côté. Il divise l’espace intérieur horizontal par le nombre de colonnes et l’espace intérieur vertical par le nombre de lignes. Le plus petit quotient donne le côté commun des cases carrées, ce qui fait tenir tout le plateau. Les dimensions du plateau sont ensuite le nombre de cases sur chaque axe multiplié par ce côté. |
| 24–31 | La moitié de l’espace libre sur chaque axe centre le plateau dans la carte. Le rectangle `fond` reprend la position et la taille de `plateau`. Il reçoit la teinte de fond du plateau et un liseré de la couleur du quadrillage. |
| 33–45 | Le quadrillage intérieur apparaît à partir d’un côté de 7 unités logiques. Chaque colonne intérieure donne un segment vertical en `plateau.left + colonne * tailleCase`. Chaque ligne intérieure donne un segment horizontal en `plateau.top + ligne * tailleCase`. Les boucles commencent à 1 et leurs extrémités restent dans le plateau. Son contour est déjà tracé par `fond`. |
| 46–47 | Le constructeur appelle `actualiser` pour préparer les sommets des cellules et le nombre de vivantes dès l’ouverture. |
| 49–54 | `actualiser` vide le tableau des quadrilatères et remet le compteur à zéro. Chaque quadrilatère est en retrait de `min(1, tailleCase / 8)` sur les quatre côtés. Le retrait diminue avec les petites cases. Les deux boucles parcourent toutes les lignes et colonnes. |
| 55–60 | Chaque case est lue par référence constante. Le booléen `vivante` contribue 1 ou 0 au nombre total, ce qui inclut les obstacles vivants. Une cellule morte libre passe directement à l’itération suivante et laisse voir le fond. |
| 62–64 | Le premier test choisit entre obstacle et cellule libre. Une seconde condition choisit l’ambre ou le violet pour un obstacle selon son état. Une cellule libre parvenue jusque-là est vivante et reçoit la couleur crème. |
| 65–75 | À partir de l’origine du plateau, la colonne détermine le bord gauche et la ligne le bord supérieur. Le retrait réduit la surface colorée à un carré de côté `tailleCase - 2 * retrait`. Quatre sommets de même couleur sont ajoutés dans l’ordre haut gauche, haut droite, bas droite, bas gauche. Le tableau réunit la géométrie de toutes les cases visibles. |
| 77–81 | `dessiner` envoie les couches dans l’ordre où elles doivent se superposer. La carte et le fond précèdent le quadrillage et les quadrilatères des cellules. La cible reçoit un appel `draw` pour l’ensemble des quadrilatères. |
| 83–92 | Le cadre de survol apparaît quand `celluleAuPoint` renvoie une case. La méthode multiplie sa colonne et sa ligne par `tailleCase` et ajoute l’origine du plateau. Le rectangle couvre la case, son remplissage est transparent et sa bordure claire est tracée vers l’intérieur grâce à une épaisseur négative. Cette épaisseur a pour valeur absolue le même minimum que le retrait des cases. |
| 94–97 | `celluleAuPoint` reçoit déjà un point en coordonnées logiques. `plateau.contains` accepte les points du rectangle de cases, avec les bords gauche et haut inclus et les bords droit et bas exclus. Le fond autour du plateau ou la carte des commandes donnent donc `std::nullopt`. |
| 98–101 | Le calcul soustrait l’origine du plateau puis divise par le côté d’une case. La conversion en `int` retient la partie entière des valeurs positives ou nulles. Les deux `std::min` bornent le résultat au dernier indice pour couvrir les arrondis près du bord. Le vecteur résultat stocke la colonne dans `x` et la ligne dans `y`. Ce calcul inverse les positions de dessin des lignes 65–68 et 85–86. |
| 103–105 | `nombreVivantes` lit le dernier total mémorisé. Le panneau obtient ce compte à chaque image à partir du calcul déjà effectué lors de l’actualisation de la grille. |

### [Panneau_commandes.h](../Graphique/Panneau_commandes.h)

| Lignes | Explication |
| --- | --- |
| 1–4 | La protection d’en-tête est suivie de `<cstddef>` pour `std::size_t` et de `<string>` pour `std::wstring`. |
| 6–8 | Les en-têtes SFML définissent les couleurs, la police stockée par valeur et les positions à deux composantes utilisées dans les signatures. |
| 10–15 | `Simulation`, `sf::RenderTarget` et `sf::String` sont déclarés à l’avance pour leurs paramètres passés par référence. |
| 17–21 | `PanneauCommandes` expose un constructeur et `estDisponible`. Le booléen permet à `Graphique` de choisir la place accordée au panneau lors de la construction de l’interface. |
| 22–23 | `dessiner` reçoit la cible, la simulation en lecture seule, le nombre de vivantes, le délai et la pause. Le message est transmis par référence constante pour éviter une copie. |
| 25–31 | Les méthodes privées distinguent le rendu d’un texte, d’un raccourci et d’une pastille de légende. Le texte prend une taille, une couleur et un booléen `gras` qui vaut `false` par défaut. Le raccourci associe un symbole et un libellé, et `actif` vaut `true` par défaut. Les signatures à base de `wchar_t` acceptent les libellés larges accentués. |
| 33–35 | `police` est conservée dans le panneau pendant la durée d’utilisation des textes. `disponible` mémorise le résultat de son chargement. |

### [Panneau_commandes.cpp](../Graphique/Panneau_commandes.cpp)

| Lignes | Explication |
| --- | --- |
| 1–11 | Le fichier charge sa déclaration, `<algorithm>` pour le maximum utilisé dans la largeur des touches et les types SFML nécessaires pour dessiner rectangles, textes et sommets. `Disposition_graphique.h` définit la mise en page. `Simulation.h` donne accès à l’état, au compteur et à la grille. |
| 13–18 | Le constructeur charge `Graphique/ressources/tuffy.ttf` depuis le répertoire de lancement et initialise `disponible` avec le résultat. `estDisponible` renvoie ce résultat à `Graphique`. |
| 20–25 | `dessiner` reçoit toutes les données à afficher au moment du rendu. Un chargement de police échoué fait sortir immédiatement de la méthode, ce qui laisse place à la grille élargie prévue dans `Graphique::lancer`. |
| 27–32 | Le titre « Jeu de la vie » est tracé en gras dans le coin supérieur du contenu. La simulation fournit la grille par référence constante. `std::to_wstring` assemble la hauteur, la largeur et le total de vivantes avec les séparateurs du texte. La ligne des dimensions est dessinée sous le titre avec la couleur secondaire. |
| 33–35 | Un message non vide est tracé à gauche, sous les dimensions, en ambre. Il rend visibles les refus signalés par le placement de motif ou le clic gauche. |
| 37–39 | Trois entrées de légende sont alignées sous le plateau. Leurs pastilles associent chacune une couleur aux états affichés, soit cellule vivante libre, obstacle vivant et obstacle mort. |
| 41–48 | Le code reprend le rectangle `carteCommandes` et calcule son coin supérieur gauche dans `origine`. Il dessine une carte bordeaux avec une bordure. Les positions suivantes dans le panneau sont des décalages à partir de cette origine. |
| 50–57 | `enCours` traduit l’état métier en booléen. Le texte prend d’abord la valeur liée à `enPause`, puis est remplacé par le motif d’arrêt pour `Stable` ou `LimiteAtteinte`. L’accent du statut et de la barre est ambre uniquement si les deux booléens `enCours` et `enPause` sont vrais. Il est crème dans les autres cas. |
| 58–62 | Le compteur associe la génération courante à la limite sous la forme « courante / limite ». Le libellé « Génération », le compteur en gros caractères et le statut sont dessinés sur trois lignes avec des tailles et des couleurs propres à leur rôle. |
| 64–68 | La largeur de la barre est celle de la carte diminuée de deux marges de 18 unités, soit 324. Un fond de 5 unités de haut est dessiné sur toute cette largeur, à 115 unités du haut de la carte. |
| 69–74 | La fraction `avance` vaut la génération divisée par la limite en virgule flottante. Une limite de zéro donne directement une fraction de 1 pour l’exécution terminée d’emblée et évite une division par zéro. Le même rectangle est redimensionné à `largeurBarre * avance` et dessiné avec la teinte d’accent par-dessus son fond. |
| 76–79 | Sous la barre, le code affiche le délai en millisecondes par génération sur la gauche. Le booléen `estTorique` choisit « Grille torique » ou « Bords classiques » sur la droite. |
| 81–85 | Un rectangle d’une unité de haut et de même largeur que la barre crée le premier séparateur à 166 unités du haut. Le libellé « Commandes » commence la section suivante. |
| 87–91 | Les deux flèches et Espace prennent `enCours` comme indicateur visuel d’activation. La ligne N utilise la conjonction `enCours && enPause`. Les quatre raccourcis sont empilés à gauche du panneau. |
| 92–93 | R et T s’affichent sous les réglages de temps. Le paramètre par défaut `actif = true` leur donne la teinte des commandes disponibles. |
| 95–98 | Le séparateur est réutilisé à une position plus basse. Les deux commandes de souris sont tracées en dessous, dans l’ordre clic gauche puis clic droit. |
| 100–105 | Le titre « Motifs au pointeur » introduit trois raccourcis alignés à la même hauteur. Les libellés Planeur, Clignotant et Bloc sont associés aux chiffres 1, 2 et 3. |
| 107–117 | `dessinerTexte` construit un `sf::Text` local avec le contenu, la police du panneau et la taille demandée. Il applique la position et la couleur. Si `gras` vaut `true`, il applique `sf::Text::Bold`. Le dernier appel envoie le texte à la cible. |
| 119–128 | `dessinerRaccourci` convertit le symbole large en `sf::String` et prend le maximum entre 28 unités et 12 plus 7 unités par caractère pour dimensionner le pavé. Il crée une forme de 25 unités de haut, l’installe à la position demandée, puis dessine son fond et son contour. |
| 130–131 | `actif` sélectionne la teinte claire ou secondaire qui sert au symbole et au libellé. Le centre du pavé est calculé avec la moitié de sa largeur et 12,5 unités sur l’axe vertical. |
| 132–140 | Les flèches sont tracées géométriquement. L’axe vertical croît vers le bas, donc `sens` vaut −1 pour la flèche haute et 1 pour la flèche basse. La pointe est décalée de 6 unités dans ce sens. Trois paires de sommets relient la pointe à la tige et aux deux côtés obliques. `draw(fleche, 6, sf::Lines)` trace les trois segments. |
| 141–149 | Les autres symboles utilisent un texte de taille 15. `getLocalBounds` fournit son rectangle dans le repère du texte. L’origine est placée au centre de ce rectangle, puis le texte est positionné au centre du pavé pour que le symbole y soit centré. Le code applique sa couleur et le dessine. |
| 151–152 | Le libellé est tracé à 12 unités à droite du pavé et à 2 unités de son bord haut, dans la même teinte que le symbole. |
| 154–161 | `dessinerLegende` crée une pastille carrée de côté 12, la décale de 5 unités vers le bas, lui applique la couleur de l’état et la dessine. Le texte associé commence 20 unités à droite de la position de départ de la pastille. |

## La compilation et les cibles Make

GNU Make lit ce fichier depuis la racine du dépôt. [Makefile](../Makefile)

### Les options de compilation et d’édition des liens

| Lignes | Explication |
| --- | --- |
| 1 | `CXXFLAGS ?=` fixe les options C++ par défaut si la variable est encore indéfinie. `-std=c++17` sélectionne le langage utilisé par le projet. `-Wall` et `-Wextra` activent des groupes d’avertissements du compilateur. |
| 2 | `THREAD_FLAGS ?= -pthread` donne une valeur par défaut aux options de gestion des threads. Avec le compilateur utilisé ici, `-pthread` configure la compilation pour les threads et fournit l’option de liaison correspondante. La recette utilise la même variable aux deux étapes. |
| 3 | `SFML_LIBS` énumère les bibliothèques de rendu, de fenêtre et de services système liées dans l’application. |

### Le compilateur et les bibliothèques sous Windows

| Lignes | Explication |
| --- | --- |
| 5–6 | Si la variable `OS` vaut `Windows_NT`, le bloc Windows fixe le suffixe `.exe`. Ce suffixe sera ajouté aux binaires des lignes 40 et 43. |
| 8–9 | Le commentaire situe le compilateur attendu. `SFML_INSTALL` donne le chemin de l’installation SFML 2.6.2 prévue sur cette machine. |
| 10–12 | `wildcard` cherche un fichier de bibliothèque à cet emplacement. La barre oblique inverse protège l’espace de `Program Files` dans le motif de recherche. Lorsque le chemin existe, `SFML_DIR ?=` fixe le répertoire de SFML par défaut. `endif` ferme ce test. |
| 13–15 | Le Makefile sélectionne le compilateur livré avec SFML si trois conditions sont remplies. Le répertoire SFML correspond à cette installation, `origin CXX` indique que Make utilise son compilateur par défaut et `wildcard` trouve le `g++.exe` attendu. |
| 16–20 | Si les trois conditions sont réunies, `MINGW_BIN` conserve le dossier du compilateur et `CXX` prend le chemin complet de `g++.exe`. Les guillemets protègent les espaces pour l’interpréteur de commandes. Les trois `endif` ferment les conditions imbriquées. |
| 22–25 | Le commentaire annonce le choix d’interpréteur. `findstring` recherche `mingw` dans `MAKE_HOST`. Pour le Make natif de MinGW, `SHELL` vaut `cmd.exe` et `WINDOWS_CMD` indique aux recettes de dossiers et de nettoyage d’utiliser la syntaxe Windows. |
| 26–28 | Si `SFML_DIR` est renseigné, `export PATH` transmet un chemin de recherche aux programmes lancés par Make. Il place en tête le dossier du compilateur lorsqu’il est défini, puis le dossier `bin` de SFML et le `PATH` existant. Les séparateurs `;` correspondent au format Windows. Cette recherche permet de trouver les DLL de SFML et de la chaîne MinGW lors de l’exécution. |
| 29–32 | Sous Windows avec l’autre interpréteur, notamment celui de MSYS2, `cygpath -u` convertit les chemins ajoutés au format utilisé par le shell. Le séparateur de `PATH` est alors `:`. Les deux `endif` ferment la sélection du chemin, puis le bloc Windows. |
| 34–37 | Lorsqu’un dossier SFML est renseigné, `SFML_CPPFLAGS` indique où chercher ses en-têtes avec `-I` et `SFML_LDFLAGS` indique où chercher ses bibliothèques avec `-L`. Ces variables servent dans les recettes graphiques. |

### Les noms des exécutables et la liaison des objets

| Lignes | Explication |
| --- | --- |
| 39–40 | `BUILD_DIR` désigne `build`. `TARGET` assemble le chemin de l’application et le suffixe de la plateforme. |
| 41 | `wildcard` énumère les fichiers `.cpp` dans `src` et `Graphique`. |
| 42 | `patsubst` transforme chaque chemin source en chemin d’objet. Par exemple, `src/Grille.cpp` devient `build/src/Grille.o`. Le caractère `%` représente la partie du chemin conservée par la substitution. |
| 43 | `TEST_TARGET` désigne l’exécutable `build/test_jeu` avec le suffixe de la plateforme. |
| 44 | `TEST_OBJECTS` commence par `build/tests/test_jeu.o`, qui fournit le `main` de la suite. `addprefix` ajoute `build/src/` aux cinq objets qui fournissent les cellules, la grille, les règles, la simulation et les entrées-sorties de grille. Les objets de `src` communs à l’application et aux tests peuvent être réutilisés. |
| 46 | `.PHONY` déclare des noms de commandes. La recette de `test` reste exécutable même en présence d’un fichier ou d’un dossier nommé `test`. |
| 47 | `.DELETE_ON_ERROR` demande à Make de supprimer une cible modifiée si sa recette échoue. Ainsi, un résultat de compilation partiellement produit ne sert pas de résultat à jour au prochain lancement. |
| 49 | `all` demande la construction de l’application. Cette première cible ordinaire sert de cible par défaut. |
| 51–52 | Le binaire de l’application dépend de ses objets. `$(CXX)` lance le compilateur en mode liaison. `$^` fournit la liste des dépendances, `-o "$@"` nomme le fichier de sortie et les variables suivantes ajoutent les chemins, les bibliothèques et les options de threads. |
| 54–55 | Le binaire de test dépend de la liste `TEST_OBJECTS`. Sa recette lie le programme de test et les composants du moteur avec `THREAD_FLAGS` et les bibliothèques supplémentaires éventuelles de `LDLIBS`. |

### Les objets, les en-têtes et les répertoires

| Lignes | Explication |
| --- | --- |
| 57 | La règle à motif de `build/src/%.o` associe chaque objet à son fichier `src/%.cpp` et au `Makefile`. Une modification du source ou du Makefile peut déclencher la recompilation. La dépendance après `\|` impose la création du dossier avant la recette. Sa date n’entre pas dans le calcul de l’ancienneté de l’objet. |
| 58 | `-Iinclude` et `-IGraphique` ajoutent les dossiers d’en-têtes. `CPPFLAGS` laisse la place aux options de prétraitement et `CXXFLAGS` aux options C++. `THREAD_FLAGS` apporte `-pthread` aux fichiers de `src`. `-c "$<"` compile le premier prérequis et `-o "$@"` désigne l’objet cible. |
| 58, 61, 64 | `-MMD` produit un fichier `.d` qui consigne les dépendances vers les en-têtes du projet. `-MP` ajoute des règles auxiliaires pour que Make puisse relire ces informations après le retrait ou le renommage d’un en-tête. |
| 60–61 | Les sources graphiques ont leur règle à motif et leur dossier d’objets. `SFML_CPPFLAGS` complète les chemins d’en-têtes pour la compilation de SFML côté application. |
| 63 | La règle à motif de `build/tests/%.o` prend le fichier correspondant dans `tests`. Elle prend aussi le Makefile comme dépendance de compilation et attend la création de `build/tests`. |
| 64 | La commande compile `tests/test_jeu.cpp` avec les déclarations de `include`, les options C++ et les options de threads. Comme pour `src`, `$<` identifie le source et `$@` identifie l’objet à produire. |
| 66 | Les trois sous-répertoires attendent la création de leur dossier parent `build`. Cette dépendance d’ordre fonctionne aussi lorsque Make peut lancer plusieurs recettes simultanément. |
| 68–70 | La même recette de création s’applique à `build` et à ses trois sous-répertoires. Pour `cmd.exe`, `subst` convertit les barres obliques dans le chemin cible. `if not exist` protège l’appel à `mkdir` et `@` masque l’affichage de la commande elle-même. |
| 71–73 | Pour l’autre interpréteur de commandes, `mkdir -p "$@"` crée le dossier cible et ses parents au besoin. `endif` ferme la condition du Makefile. |
| 90–95 | `clean` retire l’arborescence des fichiers générés. Avec `cmd.exe`, `rmdir /s /q` retire le dossier présent avec son contenu. Avec l’autre interpréteur, `rm -rf` remplit ce rôle. |
| 97 | `sort` trie les objets et élimine les doublons dus au partage entre application et tests. `patsubst` change les suffixes `.o` en `.d`. `-include` lit les fichiers de dépendances qui existent et tolère leur absence au premier lancement. Une modification d’en-tête peut alors déclencher la recompilation des objets concernés. |

### Les commandes de lancement et le passage de la limite

| Lignes | Explication |
| --- | --- |
| 75 | `strip` vérifie si `FICHIER` contient une valeur après suppression des espaces périphériques. La fonction `if` insère alors le chemin entre guillemets dans la commande. Un chemin contenant des espaces parvient ainsi au programme dans un seul argument. |
| 76 | Lorsque `ITERATIONS` est renseigné, `ARG_ITERATIONS` contient deux arguments, le drapeau `--iterations` et la valeur entre guillemets. Une variable vide donne une chaîne vide. `ITERATIONS=0` donne bien `--iterations "0"`, puisque la chaîne `0` est renseignée. |
| 78–79 | `run` demande `all` puis exécute l’application en mode `tous`. Les deux variables ajoutent les options de fichier et de limite choisies pour ce lancement. |
| 81–82 | `run-console` demande l’application puis lui passe `console` suivi des arguments facultatifs. |
| 84–85 | `run-graphique` transmet `graphique` au même binaire, avec le même mécanisme d’arguments facultatifs. |
| 87–88 | `test` demande le binaire de test et l’exécute. Make considère la recette en échec lorsque le processus termine avec un code d’erreur. |

La commande `make run-graphique "FICHIER=Grille/grille.txt" ITERATIONS=120` transmet le mode `graphique`, le chemin `Grille/grille.txt`, la chaîne `--iterations` et la chaîne `120`. Le lanceur interprète la limite. Sa valeur par défaut est de 50 générations. [Lancement_mode.cpp](../src/Lancement_mode.cpp) · [Lancement_mode.h](../include/Lancement_mode.h)

## Les tests unitaires

Le binaire de test exerce les classes du Jeu de la vie et les fonctions de lecture et d’écriture à partir de données fixes. [tests/test_jeu.cpp](../tests/test_jeu.cpp)

### Les en-têtes, les données et les assertions

| Lignes | Explication |
| --- | --- |
| 1 | `Grille.h` déclare le plateau, son accès aux cellules et ses opérations d’évolution et de modification. |
| 2 | `RegleEvolution.h` déclare l’interface d’une règle et l’implémentation `RegleConway`. |
| 3 | `Simulation.h` expose le pilotage par générations, les états d’arrêt et les commandes d’édition du plateau. |
| 4 | `lecture_fichier.h` fournit les signatures de `lireGrille` et `ecrireGrille`. |
| 6 | `<chrono>` fournit l’horloge monotone qui participe au nom du dossier temporaire. |
| 7 | `<cstdlib>` fournit les codes `EXIT_SUCCESS` et `EXIT_FAILURE`. |
| 8 | `<filesystem>` fournit `std::filesystem::path` et les fonctions de gestion des fichiers et des répertoires. |
| 9 | `<fstream>` fournit `std::ofstream` pour écrire les données des essais. |
| 10 | `<iostream>` fournit `std::cout` et `std::cerr` pour le bilan et les erreurs. |
| 11 | `<stdexcept>` fournit notamment `std::runtime_error` et `std::invalid_argument`. |
| 12 | `<string>` fournit les chaînes, la conversion numérique `std::to_string` et la concaténation de messages. |
| 13 | `<system_error>` fournit `std::error_code`, utilisé pendant la suppression des fichiers temporaires. |
| 14 | `<thread>` donne accès au type d’identifiant de thread et à `std::this_thread::get_id()`. |
| 15 | `<utility>` fournit `std::move`, utilisé pour transférer les chemins dans l’objet qui les gère. |
| 16 | `<vector>` fournit le conteneur dynamique qui stocke les lignes d’une matrice de test. |
| 18 | L’espace de noms anonyme donne une portée locale au fichier pour les fonctions et objets auxiliaires. |
| 20–21 | Le commentaire définit `V` pour un obstacle vivant et `M` pour un obstacle mort. `using` crée un alias pour `std::vector<std::string>`. Une chaîne représente une rangée et chaque caractère désigne une case. `1` et `0` représentent les états vivant et mort ordinaires. |
| 23 | `conway` construit une instance constante de la règle classique. Elle vit pendant le programme et peut être passée par référence aux grilles et aux simulations. |
| 25 | `exiger` reçoit une condition et le message à afficher en cas d’échec. La référence constante évite de recopier un message déjà construit. |
| 26–29 | `!condition` vaut vrai quand l’assertion échoue. `throw` interrompt alors le scénario avec une `std::runtime_error` construite à partir du message. Lorsque la condition est remplie, l’exécution reprend à l’appelant après la fin de `exiger`. |
| 31–32 | Le modèle de fonction `verifierException` est paramétré par le type d’exception et le type de l’action. L’appel précise le premier, par exemple `verifierException<std::runtime_error>`. Le compilateur déduit le type de la fonction ou de la lambda passée en argument. |
| 33–34 | Le bloc `try` exécute l’action par l’expression `action()`. |
| 35–37 | `catch (const Exception&)` intercepte une exception du type attendu ou d’un type qui en dérive publiquement. Le `return` termine l’assertion avec succès. Une exception d’un autre type poursuit sa remontée. |
| 38–39 | Si l’action se termine normalement, le contrôle arrive à `throw`. L’exception créée signale que l’action aurait dû échouer. |

### La construction et la comparaison des grilles

| Lignes | Explication |
| --- | --- |
| 41–42 | `creerGrille` reçoit la matrice de préparation en lecture seule et crée une vraie `Grille`. Le premier argument du constructeur est la largeur fournie par la première chaîne. Le second est la hauteur donnée par le nombre de chaînes. Les données des scénarios contiennent au moins une chaîne et `static_cast<int>` adapte le type des tailles à la signature du constructeur. |
| 43–44 | La boucle parcourt les lignes. Avant de lire leurs caractères, l’assertion exige que chacune ait la largeur de la première. |
| 45–46 | La boucle intérieure parcourt les colonnes et récupère le caractère à l’intersection de la ligne et de la colonne. Les deux indices commencent à zéro. |
| 47–49 | Pour `'1'` ou `'V'`, `definirVie(..., true)` rend la case vivante. La valeur de retour doit confirmer que l’opération a réussi. |
| 50–52 | Pour `'V'` ou `'M'`, `definirObstacle(..., true)` fige la case après la préparation de son état vivant ou mort. Un `'V'` doit donc passer par les deux conditions successives. Un `'M'` part de l’état mort donné par le constructeur. |
| 53–56 | Les deux boucles se terminent et `return grille` remet le plateau préparé à l’appelant. |
| 58–59 | `lireEtat` traduit une grille en matrice de caractères. La construction crée autant de chaînes de `'0'` que de lignes et donne à chacune la largeur du plateau. |
| 60–62 | Les boucles visitent toutes les coordonnées. `getCellule` fournit une référence constante à la cellule réelle, consultée sur place. |
| 63–64 | Si `estObstacle()` vaut vrai, l’opérateur conditionnel choisit `'V'` lorsque `estVivante()` est vrai et `'M'` dans l’autre cas. |
| 65–67 | Pour une case ordinaire, le même opérateur choisit `'1'` si elle vit et `'0'` si elle est morte. Le caractère est écrit dans la matrice locale. |
| 68–71 | Les boucles terminent la conversion et la fonction retourne la matrice obtenue. |
| 73–74 | `verifierGrille` reçoit la grille réelle, la matrice attendue et le nom du scénario. Elle convertit la grille et garde le résultat dans `observee`. |
| 75 | La première assertion compare le nombre de lignes avant tout accès par indice. |
| 76–78 | Pour chaque ligne, la deuxième assertion exige la même largeur. Ensuite la boucle intérieure visite ses colonnes. `std::size_t` correspond au type renvoyé par `size()`. |
| 79–81 | Les deux lectures sortent les caractères attendu et observé. La condition `!=` détecte la première case différente. |
| 82–84 | Le message rassemble le nom du scénario, les coordonnées et les deux caractères. `std::to_string` convertit les indices pour les ajouter à la chaîne. |
| 85–88 | En l’absence d’écart, le contrôle atteint la fin des boucles puis revient à l’appelant. Chaque position a alors été comparée, y compris le statut d’obstacle. |

### La fonction de test avec un nombre arbitraire de générations

| Lignes | Explication |
| --- | --- |
| 90–91 | `verifierEvolution` reçoit une grille de départ par valeur, la matrice attendue par référence constante, un nombre d’itérations, un contexte et un nombre de travailleurs. Le passage par valeur donne une copie de travail indépendante pour chaque essai. La valeur par défaut `1` sélectionne le calcul séquentiel. |
| 92–94 | La boucle commence à `0`. Elle appelle `grille.evoluer(conway, travailleurs)` tant que le compteur est strictement inférieur à `iterations`. Chaque passage utilise le moteur de production et applique une génération à la copie. Une valeur `0` saute directement la boucle. |
| 95–97 | Après les évolutions demandées, `verifierGrille` compare la copie à la matrice attendue. Le message indique explicitement le nombre de générations demandé. |

### Le clignotant et le bloc

| Lignes | Explication |
| --- | --- |
| 99 | La première matrice de 5 lignes et 5 colonnes place le clignotant horizontal au centre. `01110` représente ses trois cases vivantes. |
| 100 | Les trois chaînes `00100` de la seconde matrice placent trois cases sur une même colonne au centre. C’est la phase verticale attendue. |
| 101 | Le bloc attendu place quatre cases en carré au centre d’une grille de 4 × 4. |
| 103–104 | `testerMotifsConway` construit le clignotant horizontal qui servira de départ aux quatre appels suivants. |
| 105 | À zéro génération, la comparaison attend la matrice horizontale d’origine. |
| 106 | À une génération, les deux extrémités horizontales meurent et deux nouvelles cases prolongent le centre verticalement. Le modèle attendu est vertical. |
| 107 | À deux générations, le clignotant retrouve sa phase horizontale. |
| 108 | À dix-sept générations, le nombre impair ramène à la phase verticale. L’appel demande trois travailleurs pour vérifier un résultat calculé en parallèle à partir du même départ. |
| 110–111 | `creerGrille` construit le bloc. Après trente générations, chaque case du carré a conservé ses trois voisines vivantes. La matrice attendue reste le bloc. |
| 112–113 | Un appel direct à `evoluer` sur le bloc avec deux travailleurs doit retourner `false`. La négation devant l’appel transforme ce résultat attendu en condition de réussite. |

### Les bords classiques et toriques

| Lignes | Explication |
| --- | --- |
| 115–117 | `RegleSansVoisin` implémente l’interface `RegleEvolution`. `final` arrête l’héritage à cette classe. `override` demande au compilateur de vérifier la redéfinition de la signature virtuelle. Le booléen de l’état actuel est laissé sans nom, car la décision de cette règle repose sur le nombre de voisines. |
| 118–120 | La règle renvoie le résultat de `voisinsVivants == 0`. Elle sert à rendre observable le comptage des voisines sur un plateau d’une case. |
| 122–123 | `testerBordsEtTore` commence par un plateau de 3 lignes et 5 colonnes où le clignotant est sur la ligne supérieure. |
| 124 | En mode classique, le centre survit en haut et une case naît au centre de la ligne du milieu. La ligne inférieure reste vide. |
| 125–126 | `activerModeTorique()` active le raccordement des bords sur le plateau de départ. La case centrale de la ligne du bas voit alors les trois voisines vivantes de la ligne du haut et naît également. |
| 128–130 | La rangée `11001` place les cases dans les colonnes 4, 0 et 1, contiguës sur le tore. Le centre en colonne 0 survit et deux naissances apparaissent au-dessus et au-dessous. La comparaison attend `10000` sur chacune des trois lignes. |
| 132–134 | La case du tore de 1 × 1 part vivante. La règle de Conway donne une case morte à la première génération, faute de voisines vivantes. |
| 135–136 | Le second calcul utilise directement la règle `RegleSansVoisin` sur la grille de départ. Pour rester vivante, la case doit recevoir un décompte égal à zéro. Ce résultat vérifie que le raccordement exclut la cellule elle-même. |
| 138–140 | Le tore de 2 × 2 commence avec trois cases vivantes. Elles se voient chacune une seule fois et survivent. La quatrième naît avec trois voisines. L’appel demande huit travailleurs pour éprouver la demande supérieure au nombre de lignes, que le moteur plafonne à deux tâches. |
| 141–142 | En repartant du même tore, cinq générations donnent encore quatre cases vivantes. Une fois le carré rempli, chaque cellule possède les trois autres cellules comme voisines distinctes. |

### Les obstacles vivants et morts

| Lignes | Explication |
| --- | --- |
| 144–146 | `testerObstacles` prépare un plateau de 5 lignes et 7 colonnes. Dans le groupe central, `V` est en `(1, 2)`, `M` en `(1, 3)` et les deux cases ordinaires vivantes en `(2, 2)` et `(2, 3)`. Le deuxième `V` est isolé en `(4, 6)`. |
| 147 | La tentative de tuer l’obstacle vivant doit retourner `false`. |
| 148 | La tentative de rendre vivant l’obstacle mort doit également retourner `false`. |
| 149 | La ligne `-1` est hors des coordonnées du plateau. `definirVie` doit refuser cette position. |
| 150 | Avec sept colonnes, les indices valides s’arrêtent à 6. La création d’un obstacle en colonne 7 doit échouer. |
| 151 | La matrice reste identique après une génération. Le `V` central compte pour la survie des deux cases ordinaires. Le `M` reste mort malgré ses trois voisines vivantes. Le `V` isolé garde sa vie malgré son isolement. |
| 152 | La même matrice est exigée après huit générations calculées avec trois travailleurs. |
| 154 | La case `(1, 3)` est libérée de son obstacle. Le paramètre `false` de `definirObstacle` désigne la levée de la protection. |
| 155–157 | La case libérée et toujours morte possède trois voisines vivantes. Elle naît à la prochaine génération, ce qui produit la rangée `00V1000`. La comparaison vérifie également le reste du plateau. |

### L’égalité entre les évolutions séquentielle et parallèle

| Lignes | Explication |
| --- | --- |
| 159–162 | Le scénario construit une grille rectangulaire de 7 lignes et 6 colonnes mêlant cases ordinaires et obstacles. Sept lignes donnent un reste dans un découpage entre trois tâches. |
| 163–164 | Le test active le tore puis copie la grille dans `parallele`. Les deux simulations de grille commencent donc avec les mêmes cellules et le même mode de voisinage. |
| 165–168 | Pour les générations 1 à 15, chaque plateau avance une fois. `sequentielle` utilise le travailleur par défaut. `parallele` demande trois travailleurs. Chaque retour indique si la génération a changé au moins une case et `contexte` retient le numéro testé. |
| 169 | `exiger` impose la même indication de changement pour les deux calculs. |
| 170–172 | `lireEtat(sequentielle)` produit la référence à comparer. `verifierGrille` compare alors toutes les cases au résultat parallèle à cette étape, avant de passer à la génération suivante. |

### Une exception levée sur un travailleur

| Lignes | Explication |
| --- | --- |
| 174–177 | `ErreurEvolution` hérite de `std::runtime_error` et nomme l’erreur recherchée par ce test. Son constructeur appelle celui de la classe de base et lui donne le message transmis à `what()`. |
| 179–181 | `RegleInterrompue` fournit une règle concrète utilisée pour provoquer une erreur contrôlée. Elle redéfinit `determinerEtatSuivant` avec la signature constante commune à toutes les règles. |
| 182–184 | La condition `&&` exige les deux propriétés. La cellule lue doit être vivante et l’identifiant du thread courant doit différer de l’identifiant de l’appelant. Dans ce cas, `throw ErreurEvolution{}` lève l’exception attendue. |
| 185–186 | Les autres appels renvoient la négation de l’état courant. Ainsi, une case morte peut recevoir un nouvel état calculé avant qu’une autre case ne déclenche l’erreur. |
| 188–190 | Le membre privé `appelant` conserve l’identifiant du thread qui construit la règle. Il est constant et les tâches peuvent le consulter simultanément. |
| 192–195 | Le scénario instancie une grille de cinq lignes avec des cases vivantes réparties et construit la règle sur le thread appelant. |
| 196 | La lambda `[&]` utilise les objets locaux par référence. Le test appelle `evoluer` avec trois travailleurs et exige la remontée de `ErreurEvolution` à partir d’un thread de calcul. |
| 197 | La comparaison à la matrice de départ exige que l’échec ait laissé toutes les cases dans leur état initial. |
| 198 | Une génération Conway est ensuite calculée sur le même plateau avec trois travailleurs. `exiger` vérifie qu’au moins une case a changé. |
| 199–200 | La matrice littérale décrit le résultat réellement attendu après cette reprise. Par exemple, la case `(1, 2)` survit et les cases `(3, 1)` et `(3, 2)` naissent. |

Cette assertion d’exception traverse le mécanisme de production. `std::async` lance les calculs sur les lignes et `std::future<T>::get()` transmet l’erreur au thread qui attend les résultats. L’application des nouveaux états vient après cette phase. [Grille.cpp](../src/Grille.cpp)

### Le fichier de test temporaire et son nettoyage

| Lignes | Explication |
| --- | --- |
| 202–204 | `FichierTemporaire` encapsule un dossier de travail et le chemin de la grille associée. Le constructeur prépare les chemins et réserve un dossier pour cette instance. |
| 205 | `std::filesystem::temp_directory_path()` récupère le dossier temporaire du système. |
| 206 | `steady_clock::now()` lit une horloge monotone. Le nombre d’unités obtenu depuis son origine fournit une partie du nom du dossier. |
| 207–210 | La boucle essaie jusqu’à cent suffixes. `dossierParent / (...)` forme un chemin avec le préfixe et le numéro de tentative. `dossier / "grille.txt"` calcule le chemin du futur fichier à l’intérieur de ce dossier. |
| 211–215 | `create_directory` renvoie `true` quand le dossier vient d’être créé. Les deux chemins sont alors transférés vers les membres avec `std::move`. Le `return` quitte le constructeur à la première création réussie. |
| 216–218 | Lorsque la boucle épuise les tentatives, `throw` signale l’impossibilité de réserver un dossier. |
| 220–221 | `= delete` rend illégales la copie et l’affectation par copie. Une seule instance reste chargée du nettoyage de ses chemins. |
| 223–227 | Le destructeur libère la ressource en fin de portée, y compris lors de la remontée d’une exception. Il supprime le fichier puis le dossier. Les surcharges de `remove` avec `std::error_code` transmettent les erreurs de suppression par ce paramètre. |
| 229–231 | `chemin() const` fournit le chemin sous forme de `std::string`, comme le demandent les fonctions de lecture et d’écriture du projet. |
| 233–234 | `ecrire` ouvre un flux de sortie au chemin réservé. L’ouverture normale de cet `ofstream` crée le fichier ou remplace son contenu. |
| 235–238 | `<<` écrit le texte reçu et `close()` ferme le flux. La conversion explicite en `bool` permet de vérifier son état après la fermeture, ce qui couvre une erreur d’ouverture, d’écriture ou de fermeture signalée par le flux. |
| 240–243 | Les deux membres privés conservent les chemins jusqu’au nettoyage. La dernière accolade termine la classe. |

### La lecture, l’écriture et les fichiers invalides

| Lignes | Explication |
| --- | --- |
| 245–247 | `testerFichiers` réserve un dossier privé. La lambda `lire` appelle chaque fois `lireGrille` sur le chemin de sa grille temporaire et retourne la grille produite. |
| 248 | Le fichier n’a pas encore été écrit. La tentative d’ouverture doit lever une `std::runtime_error`. |
| 250–251 | Le texte déclare d’abord 2 lignes et 5 colonnes. Les `\n` séparent l’en-tête et les deux rangées. La comparaison attend `01011` puis `10001` et vérifie les dimensions et les valeurs. |
| 253–255 | Le test crée une matrice distincte de 4 lignes et 3 colonnes. Il appelle la véritable fonction `ecrireGrille` pour remplir le fichier, puis le relit et compare le résultat à la matrice de départ. |
| 257–258 | Le texte `0 3` annonce une hauteur nulle. Le lecteur doit la refuser avec une exception. |
| 259–260 | Le mot `trois` à la place d’une dimension doit faire échouer sa lecture comme entier. |
| 261–262 | Le fichier annonce six cases et en fournit cinq. Le lecteur doit lever une exception lors de la case manquante. |
| 263–265 | Le fichier fournit six cases, mais inclut `2`. Le lecteur doit refuser cette valeur hors de l’alphabet `0` et `1`. À la sortie de la fonction, le destructeur de `FichierTemporaire` nettoie la grille et le dossier réservés à ces essais. |

### Les conditions d’arrêt de la simulation

| Lignes | Explication |
| --- | --- |
| 267–269 | `testerArretsSimulation` construit une simulation du bloc avec une limite de 1 et lance la première génération. |
| 270–271 | L’assertion exige `Simulation::Etat::Stable` et le compteur `1`. La stabilité est le motif d’arrêt retenu lorsqu’elle coïncide avec l’atteinte de la limite. |
| 272–273 | Une nouvelle demande d’avance garde le compteur à `1`. |
| 275–277 | La simulation du clignotant utilise une limite de 2 et trois travailleurs. À la première avance, le clignotant a changé de phase et possède encore une génération disponible. Le test exige donc l’état `EnCours`. |
| 278–281 | La deuxième demande atteint la limite. La troisième éprouve l’arrêt effectif. Le statut doit valoir `LimiteAtteinte` et le compteur doit rester à `2`. |
| 282 | Après deux évolutions, la grille exposée par la simulation doit égaler la phase horizontale initiale. |
| 284–288 | Avec une limite de zéro, une demande d’avance doit laisser la simulation à la génération zéro avec l’état `LimiteAtteinte`. La matrice attendue est celle du départ. |
| 289–291 | Une lambda construit une simulation avec la limite `-1`. `verifierException<std::invalid_argument>` exige que cette valeur soit rejetée à la construction. La capture vide `[]` convient ici, car les données utilisées dans le corps de la lambda sont accessibles à l’échelle du fichier. |

### La reprise après édition et le redémarrage

| Lignes | Explication |
| --- | --- |
| 293–295 | Le scénario part d’une grille vide de 3 × 3 et fixe une limite de 4. |
| 296–299 | La première avance fait passer la simulation à `Stable`. La seconde demande conserve le compteur à `1`, ce qui vérifie un arrêt alors que la limite est encore éloignée. |
| 300 | Le test demande de basculer la cellule centrale `(1, 1)`. Sa valeur de retour doit confirmer la modification. |
| 301–302 | La simulation doit être à nouveau `EnCours` tout en restant à la génération `1`. La commande d’édition a réactivé l’évolution sans déclencher un calcul. |
| 303–305 | Le test active le tore et transforme la cellule centrale en obstacle. La matrice `000 / 0V0 / 000` vérifie qu’elle reste vivante et devient protégée. |
| 306–308 | `redemarrer()` ramène le compteur à zéro et replace la simulation dans l’état `EnCours`, car la limite vaut 4. |
| 309–311 | Le tore doit toujours être actif. La comparaison finale retrouve les neuf cases mortes ordinaires du plateau enregistré au départ. |

### Le placement complet des motifs

| Lignes | Explication |
| --- | --- |
| 313–316 | Le scénario démarre sur une grille de 5 × 6 avec un obstacle mort en `(0, 0)` et un autre en `(4, 4)`. La simulation a une limite de 10 et passe en topologie torique. |
| 317–318 | Le bloc de 2 × 2 essayé en `(3, 3)` toucherait l’obstacle `(4, 4)`. `placerMotif` doit retourner `false`. La matrice initiale vérifie qu’aucune des autres cases du bloc n’a été posée avant le refus. |
| 319–320 | Le clignotant de largeur 3 essayé en `(3, 4)` dépasserait jusqu’à l’indice de colonne 6. Le placement doit être refusé même avec le tore actif. La comparaison vérifie que la grille garde toutes ses cases initiales. |
| 322 | Le planeur commence en `(0, 0)`. Sa forme `010 / 001 / 111` laisse inoccupée la case de l’obstacle à l’origine du rectangle. Le placement doit donc réussir. |
| 323 | Le clignotant horizontal est posé à partir de `(3, 1)`. Il remplit les colonnes 1, 2 et 3 sur la quatrième ligne. |
| 324 | Le bloc est posé à partir de `(0, 4)` et tient dans les deux dernières colonnes des deux premières lignes. |
| 325–327 | La dernière comparaison exige conjointement les deux obstacles morts et toutes les cellules vivantes des trois motifs, aux coordonnées demandées. |

### Le point d’entrée de la suite

| Lignes | Explication |
| --- | --- |
| 329 | L’accolade ferme l’espace de noms anonyme. |
| 331–332 | `main` est le point d’entrée du binaire de test. Le bloc `try` englobe les neuf scénarios. |
| 333 | Exécute les vérifications du clignotant et du bloc. |
| 334 | Exécute les vérifications de bord et de voisinage torique. |
| 335 | Exécute les vérifications des obstacles et de leur retrait. |
| 336 | Compare l’évolution séquentielle et l’évolution parallèle sur quinze générations. |
| 337 | Vérifie la propagation de l’exception et la possibilité de reprendre le calcul. |
| 338 | Exécute les lectures et écritures de fichiers temporaires. |
| 339 | Vérifie les conditions d’arrêt de `Simulation`. |
| 340 | Vérifie la reprise après édition et le redémarrage. |
| 341 | Vérifie les placements refusés et acceptés. |
| 342 | Lorsque les neuf fonctions sont revenues, `std::cout` affiche le message de réussite suivi d’un saut de ligne. |
| 343–344 | Si une exception standard sort d’un scénario, `catch` l’intercepte par référence constante. `what()` fournit le message exploitable, envoyé dans `std::cerr`. |
| 345–346 | `return EXIT_FAILURE` signale l’échec au processus qui a lancé les tests. Le scénario qui a levé l’exception est le premier échec rapporté. |
| 347–348 | À la fin du chemin de réussite, `EXIT_SUCCESS` indique à Make que le test s’est terminé normalement. |

## Les sources des diagrammes UML

Les fichiers `.puml` décrivent les diagrammes avec des instructions PlantUML. Les rendus `.svg` donnent la vue à consulter pendant la soutenance.

Dans les trois sources, `@startuml` et `@enduml` encadrent le diagramme. Les lignes `skinparam` règlent l’apparence. `backgroundColor` donne le fond, `defaultFontName` la police, `defaultFontColor` et `defaultFontSize` les réglages du texte. `titleFontSize` et `titleFontColor` ciblent le titre. `shadowing false` retire l’ombre et `ArrowColor` règle les flèches. Les réglages groupés comme `skinparam class { ... }` s’appliquent à un type de forme.

### docs/uml/classes.puml

| Lignes | Explication |
| --- | --- |
| 1–2 | Ouvre le diagramme et demande à PlantUML d’utiliser Smetana pour le placement des formes. |
| 4–11 | Règle les couleurs générales, la police, le titre, les ombres et les flèches. |
| 12 | Affiche les symboles de visibilité des membres en texte. `+` représente `public` et `-` représente `private`. |
| 13–18 | Règle le fond, les contours et le texte des blocs de classes. |
| 19–23 | Règle le contour, la couleur du titre et le gras des regroupements en packages. |
| 25–27 | Donne le titre, masque les compartiments vides et masque les icônes rondes de type. |
| 29–33 | Déclare le bloc du lanceur et ses trois opérations publiques, dont le résultat entier de `executer`. |
| 35–40 | Ouvre le package graphique et montre le délai et la pause privés avec l’opération de lancement publique de `Graphique`. |
| 42–46 | Donne les trois opérations de `VueGrille` qui reconstruisent le plateau, localisent une case et dessinent la vue. |
| 48–52 | Affiche la disponibilité et le dessin du panneau, puis ferme le package graphique. Les points de suspension abrègent les paramètres de rendu. |
| 54–70 | Crée le package métier. Le bloc `Simulation` montre ses compteurs et son statut privés, puis les opérations publiques que le lanceur et la fenêtre utilisent. |
| 72–82 | Déclare les deux énumérations avec leurs trois valeurs. `as` attribue un alias utilisé dans les relations. |
| 84–94 | Montre les dimensions, la topologie, le comptage des voisines et les opérations publiques de la grille. |
| 96–102 | Montre le drapeau d’obstacle et les opérations de la cellule. |
| 104–114 | Déclare l’état abstrait et ses implémentations vivante et morte. `{abstract}` signale une opération à redéfinir. |
| 116–123 | Déclare la règle abstraite, la règle concrète de Conway et ferme le package métier. |
| 125–127 | Montre les dépendances pointillées du lanceur vers la fenêtre, la simulation et la règle concrète. |
| 128–132 | Relie les éléments d’interface aux objets qu’ils pilotent ou consultent. Les mots `left` et `right` orientent le dessin. |
| 134 | Le losange plein indique que `Simulation` possède les deux objets de type `Grille`. Le libellé donne leurs noms. |
| 135 | La flèche indique une référence vers une seule règle abstraite par simulation. |
| 136–138 | Relie la simulation à ses énumérations et la grille au contrat de calcul. |
| 139 | Le losange plein et `1..*` indiquent qu’une grille contient au moins une cellule. |
| 140 | Représente le pointeur d’état de la cellule, avec un état associé dans les usages du modèle. |
| 141–143 | Les triangles pointent vers les classes de base. Les états concret vivant et mort héritent de `EtatCellule` et `RegleConway` hérite de `RegleEvolution`. |
| 144 | Ferme le diagramme. |

[Source du diagramme de classes](uml/classes.puml) · [Rendu](uml/classes.svg)

### docs/uml/activite.puml

| Lignes | Explication |
| --- | --- |
| 1–9 | Ouvre le diagramme et initialise le style commun. |
| 10–16 | Règle les titres des partitions et l’apparence des notes. |
| 17–26 | Donne les couleurs des activités, losanges de décision, points de départ et points d’arrivée. |
| 28–32 | Nomme le diagramme, dessine un départ, décrit la lecture des options et décide si le jeu doit se lancer. Une action PlantUML se note `:action;`. |
| 34–38 | Ouvre le chemin graphique quand le mode le demande, puis entre dans la boucle de la fenêtre. |
| 39–46 | Traite la file d’événements et attache une note à droite. Les barres verticales organisent les commandes en tableau dans la note. |
| 47–51 | Vérifie la fermeture et les trois conditions du pas automatique, état en cours, pause levée et délai écoulé. `\n` coupe les textes longs sur plusieurs lignes. |
| 52–56 | Affiche le résultat courant et explique le maintien de la grille finale dans la fenêtre. |
| 57–62 | Ferme les décisions et la boucle graphique. La branche continue après fermeture de la fenêtre. |
| 64–70 | Ouvre le chemin console quand le mode le demande. Chaque tour attend, avance, écrit et affiche. La condition est réévaluée après chaque pas. |
| 71–74 | Ferme la partition et termine le chemin de lancement normal. |
| 75–79 | Dessine le chemin d’aide ou d’erreur jusqu’au second nœud final et ferme le diagramme. |

[Source du diagramme d’activité](uml/activite.puml) · [Rendu](uml/activite.svg)

### docs/uml/sequence.puml

| Lignes | Explication |
| --- | --- |
| 1–9 | Ouvre le document et fixe son style général. |
| 10–22 | Règle l’apparence des notes, des participants, des lignes de vie, des activations et des cadres de fragments. |
| 24–25 | Donne le titre et masque les cartouches répétés en bas des lignes de vie. |
| 27–32 | Déclare les six participants. Le nom après `as` identifie chacun dans les messages suivants. Le premier représente l’appelant du pas selon le mode. |
| 34–38 | Dessine `avancer()`, active la simulation, puis dessine `evoluer` si la simulation est en cours. Le fragment `opt` représente un bloc conditionnel. |
| 40–45 | Regroupe le calcul de la prochaine grille, ajoute une note sur les tranches parallèles et commence une boucle par cellule. |
| 46–49 | La grille demande l’état courant et la propriété d’obstacle. La cellule délègue la consultation de vie à son objet d’état. Une flèche `-->` représente un retour. |
| 51–54 | Dans le premier cas du fragment `alt`, la grille compte les voisines et reçoit la décision de la règle pour une case modifiable. |
| 55–59 | Dans le cas obstacle, conserve la valeur courante. Les deux chemins se rejoignent pour stocker le résultat et détecter un changement. |
| 61–64 | Lorsque plusieurs tâches tournent, attend leurs résultats avant de sortir de la phase de calcul. |
| 66–68 | La deuxième boucle affecte à chaque cellule l’état attendu. |
| 70–72 | Rend `aChange` à la simulation, termine l’activation de la grille et montre la mise à jour du compteur et du statut. |
| 73–77 | La note détaille les statuts possibles. Une grille stable est choisie en premier, puis la limite, puis la poursuite. |
| 78–81 | Ferme le bloc conditionnel, retourne à l’appelant, termine l’activation de la simulation et ferme le diagramme. |

[Source du diagramme de séquence](uml/sequence.puml) · [Rendu](uml/sequence.svg)
