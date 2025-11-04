# La revanche de Snoopy

Un petit jeu en C pour Windows dans lequel vous incarnez Snoopy et devez récupérer 4 oiseaux par niveau tout en évitant une ou plusieurs balles et divers pièges.

Ce dépôt contient une version console (console Windows) utilisant l'API Win32 pour l'affichage et la gestion du terminal.

## Contenu du projet

- `main.c`           : point d'entrée (appel de Initialize_Game()).
- `game.c`, `game.h` : logique principale du jeu, menu, sauvegarde, scores.
- `level.c`, `level.h`: définition et chargement des niveaux.
- `object.c`, `object.h`: gestion des objets, collisions et mouvements.
- `screen.c`, `screen.h`: fonctions d'affichage sur la console (positionnement, couleurs, dessin du plateau).
- `rules.txt`        : règles du jeu affichées depuis le menu.
- `scores`           : fichier lié au stockage des scores (utilisé par le jeu).

## But du jeu

Récupérer les 4 oiseaux du niveau sans vous faire toucher par la/les balle(s). Le joueur commence avec 3 vies. Chaque niveau doit être résolu en moins de 120 secondes (selon les niveaux). Si le temps est écoulé ou que Snoopy est touché, le joueur perd une vie.

Contrôles principaux :
- Flèches directionnelles : déplacer Snoopy (haut/bas/gauche/droite)
- `p` : mettre / reprendre la pause
- `s` : sauvegarder la partie en cours
- `q` ou `Q` : quitter

## Pré-requis

- Windows (le code utilise l'API Win32 / WriteConsoleW pour les caractères Unicode)
- Un compilateur C pour Windows :
  - MinGW-w64 / gcc (MSYS2, MinGW)
  - ou Visual Studio (cl)

Assurez-vous que les fichiers sources et `rules.txt` sont dans le même dossier lorsque vous exécutez le binaire.

## Compilation

Exemples pour compiler depuis une invite PowerShell / cmd sous Windows.

Avec MinGW (gcc) :

```powershell
gcc -o snoopy.exe main.c game.c level.c object.c screen.c -Wall -Wextra
```

Remarque : selon votre installation, d'autres options d'édition de liens peuvent être nécessaires. Si vous utilisez MSYS2/MinGW-w64, installez le paquet `mingw-w64-x86_64-gcc` ou équivalent.

## Exécution

Placez-vous dans le répertoire contenant `snoopy.exe` et `rules.txt`, puis lancez :

```powershell
.\snoopy.exe
```

Le jeu ouvre une console, affiche le menu et vous permet de lancer une nouvelle partie, charger une partie sauvegardée, entrer un code de niveau (`#1`, `#2`, `#3`), consulter les règles ou les scores.

## Sauvegarde / Chargement

- Pendant une partie, appuyez sur `s` pour sauvegarder. Le jeu demande un nom de fichier et écrit les données en binaire.
- Pour charger une partie, choisissez l'option "Charger une partie" dans le menu principal et entrez le nom du fichier créé précédemment.

## Règles / Détails de gameplay

- Snoopy ne peut se déplacer que dans les quatre directions cardinales, d'une seule case à la fois.
- Attraper les 4 oiseaux du niveau permet de passer au niveau suivant.
- Toucher une balle ou subir une explosion (bombes) fait perdre une vie ou termine le niveau selon le contexte.
- Certains blocs peuvent être poussés, détruits, ou se déplacer automatiquement.

Les règles complètes sont aussi dans `rules.txt` et sont affichées depuis le menu.

## Structure des niveaux

Les niveaux sont définis dans `level.c`. Trois niveaux sont fournis avec des codes d'accès `#1`, `#2` et `#3`.
