# EcoSim

EcoSim est un simulateur de proies et de prédateurs en C++. Il modélise un
écosystème sur une grille : l'herbe repousse, les lapins s'en nourrissent et
les renards chassent les lapins. Les animaux se déplacent, dépensent de
l'énergie, peuvent se reproduire et meurent lorsqu'ils n'ont plus d'énergie
ou dépassent leur âge maximal.

## Fonctionnalités

- Grille torique : les déplacements qui dépassent un bord réapparaissent de
  l'autre côté.
- Paramètres de simulation configurables, dont la taille de la grille, le
  nombre de tours et les caractéristiques des espèces.
- Version terminal avec affichage de l'évolution et export des populations en
  CSV.
- Interface SFML optionnelle, si la bibliothèque est installée. Cette version
  graphique est encore en cours de développement.

## Prérequis

- Un compilateur C++ prenant en charge C++17.
- CMake 3.10 ou plus récent.
- Pour construire la version graphique : SFML 2.5 ou plus récent.

Sans SFML, CMake construit tout de même la version terminale et les tests.

## Compilation

Depuis la racine du dépôt :

```sh
cmake -S . -B build
cmake --build build
```

Pour activer la cible graphique sous Debian ou Ubuntu, installez SFML avant la
configuration :

```sh
sudo apt install libsfml-dev
cmake -S . -B build
cmake --build build
```

## Lancement

Lancez la simulation terminale depuis la racine du dépôt :

```sh
./build/ecosim_terminal
```

Par défaut, le programme lit `ecosim.conf`. Vous pouvez fournir un autre
fichier de configuration en argument :

```sh
./build/ecosim_terminal chemin/vers/config.conf
```

À la fin de la simulation, les statistiques de population sont exportées dans
`populations.csv`.

## Configuration

Le fichier `ecosim.conf` utilise le format `clé = valeur`. Les lignes peuvent
contenir des commentaires commençant par `#`. Il définit notamment la graine
aléatoire, les dimensions de la grille, le nombre de tours et les paramètres
de l'herbe, des lapins et des renards.

## Tests

Après la compilation, exécutez les tests avec :

```sh
./build/tests
```
