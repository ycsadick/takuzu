Game:
Ce projet est une implémentation en C d'un jeu consistant à remplir une grille de taille NxM (N(lignes) x M(colonnes))
avec des 0 et des 1 en respectant certaines règles :
- On ne met pas trois 0 ou trois 1 conséquitivement sur une ligne ou une colonne
- Chaque ligne ou colonne devrait contenir le même nombre des zéros(0) et des uns(1)
- Les jeux à deux options :
                    - "unique" qui indique qu'il n'y aura aucune ligne ou colonne idententique à une autre dans le jeu
                    - "wrapping" indique que la colonne la plus à droite est adjacente à la colonne plus à gauche et la ligne la plus haute est adjacente à la ligne la plus basse.



Prérequis;
Compilateur C (testé avec GCC) 
Make


Installation:
Cloner le dépôt Git : git clone git@gitlab.emi.u-bordeaux.fr:pt2/teams/tm09/takuzu-09g.git
Se rendre dans le répertoire du projet : cd takuzu-09g
Se positionné sur le fichier build (cd build pour )
Lancer la commande "cmake .."; et puis "make" pour compiler le projet


Utilisation:
Lancer l'exécutable ./game_sdl pour lancer le jeu en mode console.
Lancer le commande help en tappant "h" ou afficher les aides.
Cliquez sur une case de la grille pour placer un blanc et cliquez à nouveau pour placer un noir


Fonctionnalités:
Possibilité de défaire et refaire les coups avec respectivement (z et y)
Possibilité de revenir à l'état initial du jeu en appuiant sur "r"


