#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define LARGEUR 650
#define HAUTEUR 750
#define TAILLE_MAX 5

int grille[TAILLE_MAX][TAILLE_MAX]; 
int taille = 4; 
int videX, videY; 
int coups = 0; 
int niveau = 0; 

SDL_Window *fenetre = NULL;
SDL_Renderer *rendu = NULL;
TTF_Font *police = NULL, *petitePolice = NULL, *grandePolice = NULL;

typedef enum { MENU, JEU, VICTOIRE } Etat;
Etat etat = MENU;

typedef struct { int r, g, b; } RGB;

// Liste des couleurs (Jaune supprimé)
RGB couleurs[] = {
    {255,107,107}, {78,205,196}, {199,121,208}, {129,199,132},
    {255,138,101}, {100,181,246}, {240,98,146}, {121,134,203}, {174,213,129},
    {255,171,145}, {77,182,172}, {186,104,200}, {129,212,250},
    {206,147,216}, {167,255,235}, {255,158,128}, {179,229,252}, {225,190,231}
};

void initialiser() {
    int num = 1;
    for (int i = 0; i < taille; i++) {
        for (int j = 0; j < taille; j++) {
            grille[i][j] = num++;
        }
    }
    grille[taille-1][taille-1] = 0; 
    videX = videY = taille - 1;
}

int deplacer(int dy, int dx) {
    int ny = videY + dy, nx = videX + dx;
    if (ny < 0 || ny >= taille || nx < 0 || nx >= taille) return 0;
    grille[videY][videX] = grille[ny][nx];
    grille[ny][nx] = 0;
    videY = ny; videX = nx;
    return 1;
}

void melanger(int fois) {
    int dirs[4][2] = {{-1,0}, {1,0}, {0,-1}, {0,1}};
    for (int i = 0; i < fois; i++) {
        if (!deplacer(dirs[rand()%4][0], dirs[rand()%4][1])) i--;
    }
}

bool gagne() {
    int num = 1;
    for (int i = 0; i < taille; i++) {
        for (int j = 0; j < taille; j++) {
            if (i == taille-1 && j == taille-1) {
                if (grille[i][j] != 0) return false;
            } else {
                if (grille[i][j] != num++) return false;
            }
        }
    }
    return true;
}

void texte(const char *txt, int x, int y, SDL_Color c, TTF_Font *f) {
    SDL_Surface *s = TTF_RenderText_Blended(f, txt, 0, c);
    if (!s) return;
    SDL_Texture *t = SDL_CreateTextureFromSurface(rendu, s);
    SDL_FRect r = {(float)x, (float)y, (float)s->w, (float)s->h};
    SDL_RenderTexture(rendu, t, NULL, &r);
    SDL_DestroyTexture(t);
    SDL_DestroySurface(s);
}

void rect(float x, float y, float w, float h, int r, int g, int b) {
    SDL_FRect re = {x, y, w, h};
    SDL_SetRenderDrawColor(rendu, r, g, b, 255);
    SDL_RenderFillRect(rendu, &re);
    SDL_SetRenderDrawColor(rendu, 255, 255, 255, 255);
    SDL_RenderRect(rendu, &re);
}

void afficherMenu() {
    SDL_Color blanc = {255,255,255,255}, jaune = {255,215,0,255};
    texte("JEU DE TAQUIN", 180, 50, jaune, grandePolice);
    texte("Choisissez votre niveau :", 160, 150, blanc, petitePolice);
    rect(150, 220, 350, 80, 50, 200, 50);    
    texte("1 - FACILE (3x3)", 200, 245, blanc, police);
    rect(150, 320, 350, 80, 255, 165, 0);    
    texte("2 - MOYEN (4x4)", 200, 345, blanc, police);
    rect(150, 420, 350, 80, 200, 50, 50);  
    texte("3 - DIFFICILE (5x5)", 180, 445, blanc, police);
}

void afficherJeu() {
    int cell = 500 / taille;
    int offX = (LARGEUR - cell * taille) / 2;
    int offY = 120;
    for (int i = 0; i < taille; i++) {
        for (int j = 0; j < taille; j++) {
            SDL_FRect r = {(float)offX + j*cell, (float)offY + i*cell, (float)cell-4, (float)cell-4};
            if (grille[i][j] != 0) {
                RGB c = couleurs[(grille[i][j]-1) % 18];
                SDL_SetRenderDrawColor(rendu, c.r, c.g, c.b, 255);
                SDL_RenderFillRect(rendu, &r);
                char num[3]; sprintf(num, "%d", grille[i][j]);
                texte(num, (int)r.x + ((int)r.w/3), (int)r.y + ((int)r.h/3), (SDL_Color){255,255,255,255}, police);
            }
            SDL_SetRenderDrawColor(rendu, 255, 255, 255, 255);
            SDL_RenderRect(rendu, &r);
        }
    }
}

void demarrer(int niv) {
    niveau = niv;
    taille = (niv == 1) ? 3 : (niv == 2) ? 4 : 5;
    initialiser(); melanger(niv * 50);
    coups = 0; etat = JEU;
}

int main(int argc, char *argv[]) {
    srand((unsigned int)time(NULL));
    SDL_Init(SDL_INIT_VIDEO); TTF_Init();
    fenetre = SDL_CreateWindow("Jeu de Taquin", LARGEUR, HAUTEUR, 0);
    rendu = SDL_CreateRenderer(fenetre, NULL);
    police = TTF_OpenFont("C:/Windows/Fonts/arial.ttf", 30);
    petitePolice = TTF_OpenFont("C:/Windows/Fonts/arial.ttf", 20);
    grandePolice = TTF_OpenFont("C:/Windows/Fonts/arial.ttf", 50);

    bool actif = true; SDL_Event e;
    while (actif) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_EVENT_QUIT) actif = false;
            if (e.type == SDL_EVENT_KEY_DOWN) {
                SDL_Keycode k = e.key.key;
                if (etat == MENU) {
                    if (k == SDLK_1) demarrer(1);
                    if (k == SDLK_2) demarrer(2);
                    if (k == SDLK_3) demarrer(3);
                } else {
                    if (k == SDLK_UP) if(deplacer(1,0)) coups++;
                    if (k == SDLK_DOWN) if(deplacer(-1,0)) coups++;
                    if (k == SDLK_LEFT) if(deplacer(0,1)) coups++;
                    if (k == SDLK_RIGHT) if(deplacer(0,-1)) coups++;
                    if (k == SDLK_ESCAPE) etat = MENU;
                    if (gagne()) { SDL_ShowSimpleMessageBox(0, "Gagne", "Bravo !", fenetre); etat = MENU; }
                }
            }
        }
        SDL_SetRenderDrawColor(rendu, 20, 20, 30, 255);
        SDL_RenderClear(rendu);
        if (etat == MENU) afficherMenu(); else afficherJeu();
        SDL_RenderPresent(rendu);
        SDL_Delay(16);
    }
    TTF_Quit(); SDL_Quit(); return 0;
}