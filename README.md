# Démineur – Jeu développé en langage C

## Présentation
Mon premier projet informatique : réalisation d'un jeu de démineur en langage C dans le cadre de ma première année de Licence Informatique.

Le joueur doit découvrir les cases d'une grille sans déclencher les mines.

## Fonctionnalités
- Grille de jeu de 10 × 10.
- Placement aléatoire de 10 mines.
- Calcul des mines présentes autour de chaque case.
- Révélation automatique des cases vides grâce à la récursivité.
- Gestion des conditions de victoire et de défaite.

## Technologies et notions
- Langage C
- Algorithmique
- Tableaux à deux dimensions
- Fonctions et récursivité
- Génération aléatoire

## Compilation et exécution
Avec GCC installé :

```bash
gcc demineur.c -o demineur
```

Puis lancer le programme :

```bash
./demineur
```

Sous Windows, exécuter `demineur.exe` après compilation.
