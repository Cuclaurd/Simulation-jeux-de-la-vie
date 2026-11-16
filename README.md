# Projet_info_3A — EcoSim
Ce projet simule un écosystème sur une grille : de l'herbe pousse, des lapins la mangent, des renards chassent les lapins, et chaque animal vieillit, se reproduit et meurt. À l'écran, on voit la grille évoluer en couleurs et, à côté, les courbes des populations osciller en vagues décalées (le pic des renards suit celui des lapins).

Le sujet complet est dans `EcoSim simulateur proies prédateurs en C++.pdf`.

# Règles de la simulation
Le monde est une grille de 256x256 cases en tore : un animal qui sort par la droite rentre par la gauche, ce qui évite les cas particuliers aux bords. Chaque case peut contenir une touffe d'herbe (couche du sol) et au plus un animal (couche des animaux).

| Espèce | Se nourrit de | Comportement à chaque tour | Meurt si |
| :--- | :--- | :--- | :--- |
| **Herbe** | — | repousse sur une case vide avec une probabilité `herbe.pousse` | elle est mangée |
| **Lapin** | herbe | perd 1 d'énergie ; va vers une case voisine avec de l'herbe, sinon au hasard ; mange l'herbe de sa case (`+lapin.gain`) | énergie à 0 ou âge > `lapin.ageMax` |
| **Renard** | lapins | perd 1 d'énergie ; va sur une case voisine occupée par un lapin et le mange (`+renard.gain`), sinon se déplace au hasard | énergie à 0 ou âge > `renard.ageMax` |
