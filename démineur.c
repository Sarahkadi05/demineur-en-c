#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define N 10    /* Taille de la grille */
#define nm 10   /* Nombre de mines */

/* Déclaration des fonctions utilisateurs */
/* fonction pour la saisie de la grille */
void saisie_grille(char grille_1[N][N], char grille_2[N][N]);
/* fonction pour placer les mines de la grille_1 */
void place_mines(char grille_1[N][N]);
/* fonction pour calculer le nombres de mines adjacentes */
void calcule_mines(char grille_1[N][N]);
/* fonction pour afficher les grilles */
void afficher_grille(char grille[N][N]);
/* fonction pou dégager les cases vides */
void degager_cases_vides(char grille_1[N][N], char grille_2[N][N], int x, int y);
/* fonction pour la vérification de la victoire */
int verifier_victoire(char grille_1[N][N], char grille_2[N][N]);

/* Fonction principale */
int main() {
    /* Declaration et initialisation de variables */
    char grille_1[N][N]; /* Contient des mines, des chiffres et des cases vides */
    char grille_2[N][N]; /* Montre les cases cachées ou révélées */
    int x, y;
    int Gameover = 0;
    int victoire = 0;

    /* Initialisation des grilles */
    saisie_grille(grille_1, grille_2);
    place_mines(grille_1);
    calcule_mines(grille_1);

    /* Boucle de jeu */
    while (!Gameover) {
        afficher_grille(grille_2);
        /* demander au joueur de choisir une case de la grille_2 */
        printf("Entrez les coordonnées (x y) : ");
        scanf("%d %d", &x, &y);

        if (x >= N || x < 0 || y >= N || y < 0) {
            printf("Erreur ! Veuillez entrer des coordonnées entre 0 et 9 !\n");
            continue; /* Redemander les coordonnées */
        }

        if (grille_1[x][y] == 'M') {
            printf("Vous avez touché une mine! BOOM! GAME OVER\n");
            afficher_grille(grille_1);
            Gameover = 1;
        } else if (grille_1[x][y] == '0') {
            degager_cases_vides(grille_1, grille_2, x, y);
        } else {
            grille_2[x][y] = grille_1[x][y]; /* Révéler une case normale */
        }

        if (verifier_victoire(grille_1, grille_2)) {
            printf("Félicitations ! Vous avez gagné !\n");
            afficher_grille(grille_1);
            Gameover = 1;
            victoire = 1;
        }
    }

    if (!victoire) {
        printf("Merci d'avoir joué !\n");
    }

    return EXIT_SUCCESS;
}

/* Définition des fonctions */
void saisie_grille(char grille_1[N][N], char grille_2[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grille_1[i][j] = '0'; /* Initialiser la grille_1 avec des zéros */
            grille_2[i][j] = '*'; /* Initialiser la grille_2 avec des étoiles */
        }
    }
}
/* fonction pour la saisie de la grille */
void place_mines(char grille_1[N][N]) {
    srand(time(NULL)); /* Initialisation du générateur de nombres aléatoires */
    int ligne, colonne, places_mines = 0;
    while (places_mines < nm) {
        ligne = rand() % N;
        colonne = rand() % N;
        if (grille_1[ligne][colonne] != 'M') {
            grille_1[ligne][colonne] = 'M';
            places_mines++;
        }
    }
}

void calcule_mines(char grille_1[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (grille_1[i][j] == 'M') continue;

            int nbmines = 0;
            /* Dcolonne pour le décalage vertical, Dligne pour le décalage horizontal */
            for (int Dligne = -1; Dligne <= 1; Dligne++) {
                for (int Dcolonne = -1; Dcolonne <= 1; Dcolonne++) {
                    int x = i + Dligne, y = j + Dcolonne;
                    if ((x >= 0 && x < N) && (y >= 0 && y < N) && grille_1[x][y] == 'M') {
                        nbmines++;
                    }
                }
            }
            grille_1[i][j] = '0' + nbmines;
        }
    }
}

void afficher_grille(char grille[N][N]) {
    printf("  ");
    for (int j = 0; j < N; j++) {
        printf("%d ", j); /* Afficher les indices de colonnes */
    }
    printf("\n");

    for (int i = 0; i < N; i++) {
        printf("%d ", i); /* Afficher l'indice de ligne */
        for (int j = 0; j < N; j++) {
            printf("%c ", grille[i][j]);
        }
        printf("\n");
    }
}

void degager_cases_vides(char grille_1[N][N], char grille_2[N][N], int x, int y) {
    /* vérifier la validité des coordonnées */
    if (x < 0 || x >= N || y < 0 || y >= N || grille_2[x][y] != '*' || grille_1[x][y] == 'M') 
    {
        return; /* sortir completement de la fonction */
    }

    grille_2[x][y] = grille_1[x][y];

    if (grille_1[x][y] == '0') /* si c'est une case vide alors propager */
    {
        for (int Dligne = -1; Dligne <= 1; Dligne++)
        {
            for (int Dcolonne = -1; Dcolonne <= 1; Dcolonne++) 
            {
                if (Dligne != 0 || Dcolonne != 0) 
                {
                    degager_cases_vides(grille_1, grille_2, x + Dligne, y + Dcolonne);
                }
            }
        }
    }
}

int verifier_victoire(char grille_1[N][N], char grille_2[N][N]) 
{
    int cases_cachees = 0;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (grille_2[i][j] == '*') {
                cases_cachees++;
            }
        }
    }
    return cases_cachees == nm; /* Victoire si seules les mines restent cachées */
}
