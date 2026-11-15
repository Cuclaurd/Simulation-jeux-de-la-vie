# Architecture du projet EcoSim

EcoSim est un simulateur d'écosystème écrit en C++. Il représente une grille contenant de l'herbe, des lapins et des renards. À chaque tour, les organismes évoluent, se nourrissent, se déplacent, se reproduisent ou meurent.

## 1. Architecture générale

Le projet est organisé en plusieurs couches :

```text
┌─────────────────────────────────────────────┐
│ apps/                                       │
│ Programmes exécutables                      │
│ main_terminal.cpp / main_sfml.cpp           │
└──────────────────────┬──────────────────────┘
                       │ utilise
┌──────────────────────▼──────────────────────┐
│ src/affichage/                              │
│ Affichage terminal ou graphique             │
└──────────────────────┬──────────────────────┘
                       │ lit
┌──────────────────────▼──────────────────────┐
│ src/moteur/ + include/eco/                  │
│ Coeur de la simulation                      │
│ Monde, animaux, herbe, grille, hasard...    │
└──────────────────────┬──────────────────────┘
                       │ configure
┌──────────────────────▼──────────────────────┐
│ ecosim.conf                                 │
│ Paramètres de la simulation                 │
└─────────────────────────────────────────────┘
```

Les fichiers `.hpp` déclarent les classes et les fichiers `.cpp` les implémentent.

## 2. Fichiers situés à la racine

### `CMakeLists.txt`

Ce fichier explique à CMake comment compiler le projet. Il :

1. impose le C++17 ;
2. active les avertissements `-Wall -Wextra -Werror` ;
3. récupère les fichiers du moteur dans `src/moteur/` ;
4. crée la bibliothèque statique `ecosim` ;
5. compile le programme terminal ;
6. compile le programme SFML si SFML est installée ;
7. compile les tests.

```text
src/moteur/*.cpp
        │
        ▼
bibliothèque ecosim
        │
        ├── ecosim_terminal
        ├── ecosim_sfml
        └── tests
```

Le moteur est donc partagé par les deux applications et par les tests.

### `README.md`

Documentation du projet. Il décrit :

- le but du simulateur ;
- les règles herbe/lapin/renard ;
- l'organisation des dossiers ;
- les commandes de compilation ;
- la répartition des tâches ;
- les parties marquées `TODO (A)` et `TODO (B)`.

Il ne participe pas directement à l'exécution du programme.

### `ecosim.conf`

Fichier de configuration lu au lancement :

```text
grille.largeur = 80
grille.hauteur = 40
lapin.initial = 200
renard.initial = 30
tours = 1000
```

Ces valeurs déterminent :

- la taille de la grille ;
- le nombre initial de lapins et de renards ;
- l'énergie des animaux ;
- les gains de nourriture ;
- les probabilités de reproduction ;
- l'âge maximal ;
- le nombre de tours.

Le fichier est lu par `Config`, puis utilisé par `Monde`, `Animal`, `Lapin` et `Renard`.

### `.gitignore`

Indique à Git quels fichiers ne doivent pas être suivis, généralement :

- le dossier `build/` ;
- les fichiers compilés ;
- les fichiers temporaires ;
- les fichiers générés comme `populations.csv`.

## 3. Classes de base du modèle

### `include/eco/Position.hpp` et `src/moteur/Position.cpp`

`Position` représente une coordonnée dans la grille :

```cpp
struct Position {
    int x;
    int y;
};
```

La classe fournit aussi les opérations entre positions, comme l'addition et la comparaison.

Elle est utilisée par :

- `Grid` ;
- `Organisme` ;
- `Animal` ;
- `Herbe` ;
- `Monde`.

```text
Position
   │
   ├── Grid
   ├── Organisme
   └── déplacements des animaux
```

### `include/eco/Espece.hpp` et `src/moteur/Espece.cpp`

`Espece` définit les types d'organismes :

```cpp
enum class Espece {
    HERBE,
    LAPIN,
    RENARD
};
```

La fonction `nomEspece` permet d'obtenir un nom lisible :

```text
HERBE  → "herbe"
LAPIN  → "lapin"
RENARD → "renard"
```

Cette énumération est utilisée pour :

- identifier les organismes ;
- compter les populations ;
- afficher les espèces ;
- exporter les statistiques ;
- manipuler les clés de configuration.

## 4. La grille

### `include/eco/Grid.hpp`

`Grid<T>` est une grille générique. Elle contient :

- une largeur ;
- une hauteur ;
- un tableau de cases ;
- une valeur initiale ;
- des fonctions d'accès aux cases ;
- la gestion des voisins ;
- la gestion du tore.

Exemples d'utilisation :

```cpp
Grid<Herbe*> m_sol;
Grid<Animal*> m_animaux;
```

La grille est un template, donc son implémentation reste dans le fichier `.hpp`.

### Gestion du tore

Si la grille fait 80 cases de large :

```text
x = -1  devient x = 79
x = 80  devient x = 0
```

Cela permet aux animaux de sortir par un bord et de réapparaître de l'autre côté.

### Place dans l'architecture

```text
Monde
 ├── Grid<Herbe*>  : couche du sol
 └── Grid<Animal*> : couche des animaux
```

La grille ne connaît pas les règles des lapins ou des renards. Elle fournit uniquement une structure spatiale.

## 5. Les organismes

### `include/eco/Organisme.hpp` et `src/moteur/Organisme.cpp`

`Organisme` est la classe abstraite de base de tous les êtres vivants.

Elle contient :

- la position ;
- l'âge ;
- l'état vivant ou mort.

Elle définit notamment :

```cpp
position()
age()
estVivant()
mourir()
agir()
espece()
```

Elle impose aussi deux fonctions virtuelles :

```cpp
virtual void agir(Monde& monde) = 0;
virtual Espece espece() const = 0;
```

Tout organisme concret doit donc savoir agir dans le monde et indiquer son espèce.

Hiérarchie :

```text
Organisme
├── Herbe
└── Animal
    ├── Lapin
    └── Renard
```

`Organisme.cpp` implémente les fonctionnalités communes :

- initialisation de la position ;
- vieillissement ;
- changement de position ;
- état vivant/mort ;
- affichage d'un organisme.

Quand un organisme meurt, `mourir()` le marque comme mort. Il n'est pas forcément supprimé immédiatement : `Monde` nettoie les organismes morts à la fin du tour.

## 6. L'herbe

### `include/eco/Herbe.hpp`

`Herbe` hérite de `Organisme`.

L'herbe :

- possède une position ;
- ne se déplace pas ;
- ne mange rien ;
- sert de nourriture aux lapins.

Elle implémente `agir(Monde&)` et `espece()`.

### `src/moteur/Herbe.cpp`

Implémente le comportement de l'herbe. L'herbe elle-même ne fait pratiquement rien pendant son action. La repousse est plutôt gérée par le monde pendant le déroulement d'un tour :

```text
Monde::tour()
   │
   └── vérifie les cases vides
           │
           └── crée de nouvelles Herbe
```

Un lapin peut manger une herbe, ce qui entraîne sa suppression.

## 7. Les animaux

### `include/eco/Animal.hpp`

`Animal` est la classe abstraite commune aux lapins et aux renards.

Elle ajoute à `Organisme` :

- une énergie ;
- la perte d'énergie ;
- le gain d'énergie ;
- la recherche de nourriture ;
- le déplacement ;
- la reproduction.

Elle déclare deux fonctions virtuelles spécialisées :

```cpp
virtual bool peutManger(const Organisme& cible) const = 0;
virtual Animal* creerPetit(Position pos) const = 0;
```

Chaque espèce peut ainsi définir ses propres règles alimentaires et de reproduction.

### `src/moteur/Animal.cpp`

Contient le comportement général d'un animal. Un tour d'animal doit suivre cette logique :

```text
1. Vieillir
2. Perdre de l'énergie
3. Vérifier s'il est encore vivant
4. Chercher une nourriture
5. Manger
6. Se déplacer
7. Tenter de se reproduire
8. Mourir si les conditions sont atteintes
```

L'animal utilise `Monde` pour accéder :

- à la grille du sol ;
- à la grille des animaux ;
- à la configuration ;
- aux cases voisines ;
- aux naissances.

## 8. Le lapin

### `include/eco/Lapin.hpp`

`Lapin` hérite de `Animal`.

Le lapin :

- mange l'herbe ;
- se déplace vers une case avec de l'herbe lorsqu'il en trouve une ;
- gagne de l'énergie après avoir mangé ;
- peut se reproduire ;
- meurt si son énergie est nulle ;
- meurt lorsqu'il dépasse son âge maximal.

Il possède également un compteur statique du nombre de lapins.

### `src/moteur/Lapin.cpp`

Implémente les règles particulières du lapin :

```text
peutManger(cible)
    vrai si la cible est une Herbe

creerPetit(position)
    crée un nouveau Lapin
```

Le compteur de lapins est augmenté à la construction et diminué à la destruction.

## 9. Le renard

### `include/eco/Renard.hpp`

`Renard` est également dérivé de `Animal`.

Le renard :

- cherche des lapins dans les cases voisines ;
- mange un lapin ;
- gagne de l'énergie après avoir mangé ;
- se déplace aléatoirement s'il ne trouve pas de lapin ;
- peut se reproduire ;
- meurt par manque d'énergie ou par vieillesse.

### `src/moteur/Renard.cpp`

Implémente les règles propres au renard :

```text
peutManger(cible)
    vrai si la cible est un Lapin

creerPetit(position)
    crée un nouveau Renard
```

Comme pour les lapins, un compteur statique conserve l'effectif des renards.

## 10. Le monde

### `include/eco/Monde.hpp`

`Monde` est la classe centrale du moteur.

Il possède :

```cpp
Config m_config;
Grid<Herbe*> m_sol;
Grid<Animal*> m_animaux;
std::vector<Animal*> m_liste;
std::vector<Animal*> m_naissances;
int m_tour;
```

| Membre | Rôle |
|---|---|
| `m_config` | Paramètres de la simulation |
| `m_sol` | Herbe présente sur la grille |
| `m_animaux` | Animal présent sur chaque case |
| `m_liste` | Liste des animaux à faire agir |
| `m_naissances` | Petits créés pendant le tour |
| `m_tour` | Numéro du tour actuel |

`Monde` est propriétaire des organismes. C'est donc lui qui doit les supprimer.

### `src/moteur/Monde.cpp`

Implémente :

- la création du monde ;
- le peuplement initial ;
- le déroulement d'un tour ;
- le comptage des espèces ;
- la destruction des organismes.

#### Création du monde

Le constructeur lit la taille de la grille dans `Config` :

```text
Config
   │
   ├── grille.largeur
   └── grille.hauteur
             │
             ▼
          Monde
             │
             ├── Grid<Herbe*>
             └── Grid<Animal*>
```

#### `peupler()`

Crée :

- l'herbe initiale ;
- les lapins initiaux ;
- les renards initiaux.

Les nombres viennent de `ecosim.conf`.

#### `tour()`

Le déroulement attendu est :

```text
Monde::tour()
    │
    ├── repousse de l'herbe
    ├── mélange des animaux
    ├── chaque animal agit
    ├── suppression des animaux morts
    ├── ajout des nouveau-nés
    └── incrément du numéro de tour
```

Les naissances ne doivent pas agir immédiatement. Elles sont ajoutées à la liste après que tous les animaux du tour ont agi.

## 11. La configuration

### `include/eco/Config.hpp`

`Config` représente la configuration chargée depuis `ecosim.conf`.

Les valeurs sont conservées dans une map :

```cpp
std::map<std::string, double> m_valeurs;
```

Exemple conceptuel :

```text
"grille.largeur" → 80
"lapin.initial"  → 200
"renard.gain"    → 10
```

La classe fournit :

```cpp
charger(fichier)
contient(cle)
set(cle, valeur)
get<T>(cle)
```

`get<T>` permet de demander une valeur sous le type souhaité :

```cpp
config.get<int>("tours");
config.get<unsigned>("graine");
config.get<double>("herbe.pousse");
```

### `src/moteur/Config.cpp`

Implémente la lecture du fichier de configuration. Il doit normalement :

1. ouvrir le fichier ;
2. lire chaque ligne ;
3. supprimer les commentaires commençant par `#` ;
4. ignorer les lignes vides ;
5. séparer la clé et la valeur autour de `=` ;
6. convertir la valeur en nombre ;
7. vérifier les bornes ;
8. stocker la valeur.

En cas d'erreur, il doit lancer `ConfigException`.

### `include/eco/ConfigException.hpp` et `src/moteur/ConfigException.cpp`

Définissent l'exception utilisée pour les erreurs de configuration :

- fichier introuvable ;
- ligne mal formée ;
- valeur invalide ;
- valeur hors limites ;
- clé inexistante.

## 12. Le hasard

### `include/eco/Hasard.hpp` et `src/moteur/Hasard.cpp`

`Hasard` centralise les opérations aléatoires de la simulation. Il est utilisé pour :

- choisir les positions initiales ;
- faire repousser l'herbe ;
- choisir les déplacements ;
- décider des reproductions ;
- mélanger les animaux ;
- choisir des cases voisines.

Le programme initialise le hasard avec la graine :

```cpp
eco::Hasard::get().initialiser(
    config.get<unsigned>("graine")
);
```

L'utilisation d'une graine permet de reproduire une simulation :

```text
Même graine + même configuration
        ↓
Même suite de choix aléatoires
```

C'est important pour les tests et le débogage.

## 13. Les statistiques

### `include/eco/Statistiques.hpp`

`Statistiques` conserve l'évolution des populations :

```cpp
std::map<Espece, std::vector<int>> m_historique;
```

Cela représente :

```text
HERBE  → [nombre au tour 1, nombre au tour 2, ...]
LAPIN  → [nombre au tour 1, nombre au tour 2, ...]
RENARD → [nombre au tour 1, nombre au tour 2, ...]
```

La classe fournit :

```cpp
enregistrer(monde)
historique(espece)
dernier(espece)
nbTours()
exporterCSV(fichier)
```

### `src/moteur/Statistiques.cpp`

À chaque tour, `Statistiques` demande au `Monde` le nombre d'organismes de chaque espèce :

```text
Monde
  │
  ├── effectif(HERBE)
  ├── effectif(LAPIN)
  └── effectif(RENARD)
          │
          ▼
     Statistiques
          │
          ▼
     historique
```

`exporterCSV` transforme ensuite l'historique en fichier exploitable par Excel, LibreOffice ou Python.

Exemple :

```csv
tour,herbe,lapin,renard
1,1200,195,28
2,1250,190,30
3,1230,185,31
```

## 14. L'affichage

### `include/eco/Afficheur.hpp`

Définit l'interface commune aux affichages :

```cpp
class Afficheur {
public:
    virtual ~Afficheur() = default;
    virtual void afficher(
        const Monde& monde,
        const Statistiques& stats
    ) = 0;
};
```

Le moteur dépend donc d'une abstraction et non d'un affichage particulier.

### `include/eco/AfficheurTerminal.hpp` et `src/affichage/AfficheurTerminal.cpp`

Déclarent et implémentent l'affichage en terminal. Ils affichent notamment :

- le numéro du tour ;
- les cases de la grille ;
- les symboles des espèces ;
- les statistiques de population.

```text
Monde + Statistiques
         │
         ▼
AfficheurTerminal
         │
         ▼
console
```

### `include/eco/AfficheurSFML.hpp` et `src/affichage/AfficheurSFML.cpp`

Déclarent et implémentent l'affichage graphique avec SFML. Ils représentent les organismes sous forme de couleurs ou de formes dans une fenêtre.

Le moteur ne dépend pas directement de SFML : seule la couche d'affichage SFML en dépend.

```text
                    ┌────────────────┐
                    │   Afficheur    │
                    │ interface      │
                    └───────┬────────┘
                            │
              ┌─────────────┴─────────────┐
              ▼                           ▼
   ┌─────────────────────┐     ┌─────────────────────┐
   │ AfficheurTerminal   │     │ AfficheurSFML       │
   │ texte dans console  │     │ fenêtre graphique   │
   └─────────────────────┘     └─────────────────────┘
```

## 15. Les applications

### `apps/main_terminal.cpp`

C'est le programme principal en mode texte.

Son déroulement est :

```text
main_terminal
      │
      ├── Config::charger()
      │       └── ecosim.conf
      │
      ├── Hasard::initialiser()
      │
      ├── création de Monde
      │
      ├── Monde::peupler()
      │
      ├── création de Statistiques
      │
      ├── création de AfficheurTerminal
      │
      ├── boucle sur le nombre de tours
      │       ├── Monde::tour()
      │       ├── Statistiques::enregistrer()
      │       └── AfficheurTerminal::afficher()
      │
      ├── export CSV
      │
      └── destruction du générateur aléatoire
```

C'est le fichier qui orchestre toutes les autres classes.

### `apps/main_sfml.cpp`

Point d'entrée de la version graphique. Il utilise :

```text
main_sfml.cpp
      │
      ├── Monde
      ├── Statistiques
      └── AfficheurSFML
```

La logique de simulation reste dans `Monde`. Ce fichier sert principalement à lancer l'application SFML.

## 16. Les tests

### `tests/tests.cpp`

Contient les tests unitaires avec `assert`.

Il teste notamment :

- l'addition de positions ;
- la comparaison de positions ;
- le comportement attendu de `Grid`.

Le test est compilé comme une application indépendante :

```text
tests.cpp
   │
   └── utilise la bibliothèque ecosim
```

## 17. Le dossier `build/`

Le dossier `build/` est généré par CMake. Il contient :

- les fichiers Ninja ou Make ;
- le cache CMake ;
- les fichiers de compilation ;
- les fichiers temporaires ;
- les exécutables compilés ;
- les fichiers objets.

Il ne faut normalement pas modifier ces fichiers manuellement.

Compilation :

```bash
cmake -S . -B build
cmake --build build
```

## 18. Déroulement complet du programme

```text
┌────────────────┐
│ ecosim.conf    │
└───────┬────────┘
        │
        ▼
┌────────────────┐
│ Config         │
│ lecture config │
└───────┬────────┘
        │
        ▼
┌────────────────┐
│ main_terminal  │
└───────┬────────┘
        │
        ├── initialise Hasard
        │
        ├── crée Monde
        │       │
        │       ├── crée Grid<Herbe*>
        │       ├── crée Grid<Animal*>
        │       └── peuple avec Herbe/Lapin/Renard
        │
        ├── crée Statistiques
        │
        └── boucle de simulation
                │
                ▼
          ┌───────────────┐
          │ Monde::tour() │
          └───────┬───────┘
                  │
                  ├── herbe repousse
                  ├── animaux agissent
                  │       ├── Lapin mange Herbe
                  │       └── Renard mange Lapin
                  ├── morts supprimés
                  └── naissances ajoutées
                          │
                          ▼
                ┌────────────────────┐
                │ Statistiques       │
                │ enregistre effectif│
                └─────────┬──────────┘
                          │
                          ▼
                ┌────────────────────┐
                │ Afficheur          │
                ├────────────────────┤
                │ Terminal ou SFML   │
                └────────────────────┘
```

## 19. Résumé fichier par fichier

| Fichier ou dossier | Rôle principal |
|---|---|
| `CMakeLists.txt` | Compile tout le projet |
| `README.md` | Documentation |
| `ecosim.conf` | Paramètres de simulation |
| `Position.hpp/.cpp` | Coordonnées dans la grille |
| `Espece.hpp/.cpp` | Types d'espèces |
| `Grid.hpp` | Grille générique en tore |
| `Organisme.hpp/.cpp` | Classe de base des êtres vivants |
| `Animal.hpp/.cpp` | Comportement commun aux animaux |
| `Herbe.hpp/.cpp` | Nourriture des lapins |
| `Lapin.hpp/.cpp` | Proie herbivore |
| `Renard.hpp/.cpp` | Prédateur carnivore |
| `Monde.hpp/.cpp` | Gestion globale de la simulation |
| `Config.hpp/.cpp` | Lecture de la configuration |
| `ConfigException.hpp/.cpp` | Erreurs de configuration |
| `Hasard.hpp/.cpp` | Génération aléatoire |
| `Statistiques.hpp/.cpp` | Historique des populations |
| `Afficheur.hpp` | Interface d'affichage |
| `AfficheurTerminal.hpp/.cpp` | Affichage console |
| `AfficheurSFML.hpp/.cpp` | Affichage graphique |
| `main_terminal.cpp` | Lancement en terminal |
| `main_sfml.cpp` | Lancement avec SFML |
| `tests.cpp` | Tests unitaires |
| `build/` | Fichiers générés par la compilation |

Le fichier le plus important est `src/moteur/Monde.cpp`, car il coordonne les grilles, les organismes, les naissances, les morts et le déroulement des tours.
