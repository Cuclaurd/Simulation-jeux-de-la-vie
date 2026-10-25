# Projet_info_3A
Ce projet simule un écosystème sur une grille : de l'herbe pousse, des lapins la mangent, des renards chassent les lapins, et chaque animal vieillit, se reproduit et meurt. À l'écran, on voit la grille évoluer en couleurs et, à côté, les courbes des populations osciller en vagues décalées (le pic des renards suit celui des lapins).

# Règles de la simulation
Le monde est une grille de 256x256 cases en tore : un animal qui sort par la droite rentre par la gauche, ce qui évite les cas particuliers aux bords. Chaque case est caractérisé par un environnement et au plus un animal (couche des animaux).

On peut diviser ca en deux categories :
* environnement 
    * NONE 
    * grass : repousse sur une case vide avec une probabilité
    * water : ralentit **peut etre** les fox qui traversent l'envirement water en 2 tours au lieu de 1. 
    * rock : obstacle solide

* animal
    
    Chaque animal possede : 
    * une esperence de vie 
    * une energie 
    * une position (x,y)
    * une condition de reproduction ? 
    * un champ de vision si predateur voit une proie elle se dirige vers elle et sinon l'inverse. 

        * rabbit 
        
        * fox 








Sources : 
1. [Modèle proie-prédateur](https://moodle.enit.fr/pluginfile.php/16837/mod_resource/content/1/POONewS7.pdf)

2. [Simulation d’un petit écosystème](http://www.gregory.bonnet.free.fr/tutorials/agents/sma-tp-02.pdf)