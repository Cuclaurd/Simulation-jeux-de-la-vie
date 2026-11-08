# Projet_info_3A — EcoSim
Ce projet simule un écosystème sur une grille : de l'herbe pousse, des lapins la mangent, des renards chassent les lapins, et chaque animal vieillit, se reproduit et meurt. À l'écran, on voit la grille évoluer en couleurs et, à côté, les courbes des populations osciller en vagues décalées (le pic des renards suit celui des lapins).

Le sujet complet est dans `EcoSim simulateur proies prédateurs en C++.pdf`.

# Règles de la simulation
Le monde est une grille de 80x40 cases en tore : un animal qui sort par la droite rentre par la gauche, ce qui évite les cas particuliers aux bords. Chaque case peut contenir une touffe d'herbe (couche du sol) et au plus un animal (couche des animaux). La taille se règle dans `ecosim.conf`.

| Espèce | Se nourrit de | Comportement à chaque tour | Meurt si |
| :--- | :--- | :--- | :--- |
| **Herbe** | — | repousse sur une case vide avec une probabilité `herbe.pousse` | elle est mangée |
| **Lapin** | herbe | perd 1 d'énergie ; va vers une case voisine avec de l'herbe, sinon au hasard ; mange l'herbe de sa case (`+lapin.gain`) | énergie à 0 ou âge > `lapin.ageMax` |
| **Renard** | lapins | perd 1 d'énergie ; va sur une case voisine occupée par un lapin et le mange (`+renard.gain`), sinon se déplace au hasard | énergie à 0 ou âge > `renard.ageMax` |

**Reproduction** : si l'énergie dépasse le seuil de l'espèce et qu'une case voisine est libre, l'animal donne naissance à un petit sur cette case avec une probabilité donnée ; il partage alors son énergie avec lui.

# Organisation du code
Tout le code est dans le namespace `eco`.

```
├── CMakeLists.txt
├── ecosim.conf          # paramètres de la simulation
├── include/eco/         # un .hpp par classe (Grid<T> entièrement dans son .hpp)
├── src/moteur/          # .cpp du moteur -> bibliothèque libecosim
├── src/affichage/       # AfficheurTerminal.cpp, AfficheurSFML.cpp
├── apps/                # main_terminal.cpp, main_sfml.cpp
└── tests/tests.cpp      # tests unitaires avec assert
```

# Compilation
```bash
sudo apt install cmake g++ libsfml-dev   # SFML est optionnel
cmake -S . -B build
cmake --build build
./build/tests
./build/ecosim_terminal ecosim.conf
./build/ecosim_sfml                       # seulement si SFML est installé
```

# Répartition
- **A — moteur** : `Grid<T>`, `Organisme`, `Herbe`, `Animal`, `Lapin`, `Renard`, `Monde`, mémoire (valgrind).
- **B — infrastructure et affichage** : CMake, `Hasard`, `Statistiques`, `Config`, `ConfigException`, `AfficheurTerminal`, `AfficheurSFML`.

Les parties à écrire sont marquées `TODO (A)` ou `TODO (B)` dans le code. Une branche Git par fonctionnalité, et on ne fusionne dans `main` que du code qui compile.
