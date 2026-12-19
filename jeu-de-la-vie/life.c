/* Jeu de la Vie de Conway : automate cellulaire sur grille torique.
 * Deux grilles en memoire (courante / suivante), echangees a chaque generation.
 * Compilation : make     Usage : ./life [largeur] [hauteur] [generations] */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    int w, h;
    unsigned char *cur, *next;
} Grid;

static Grid grid_new(int w, int h) {
    Grid g = { w, h, calloc((size_t)w * h, 1), calloc((size_t)w * h, 1) };
    if (!g.cur || !g.next) { perror("calloc"); exit(1); }
    return g;
}

static void grid_free(Grid *g) { free(g->cur); free(g->next); }

static void grid_random(Grid *g, double density) {
    for (int i = 0; i < g->w * g->h; i++)
        g->cur[i] = ((double)rand() / RAND_MAX) < density;
}

/* Voisins vivants, les bords sont relies (tore). */
static int neighbours(const Grid *g, int x, int y) {
    int n = 0;
    for (int dy = -1; dy <= 1; dy++)
        for (int dx = -1; dx <= 1; dx++) {
            if (!dx && !dy) continue;
            int xx = (x + dx + g->w) % g->w;
            int yy = (y + dy + g->h) % g->h;
            n += g->cur[yy * g->w + xx];
        }
    return n;
}

static void step(Grid *g) {
    for (int y = 0; y < g->h; y++)
        for (int x = 0; x < g->w; x++) {
            int n = neighbours(g, x, y);
            unsigned char alive = g->cur[y * g->w + x];
            g->next[y * g->w + x] = alive ? (n == 2 || n == 3) : (n == 3);
        }
    unsigned char *tmp = g->cur; g->cur = g->next; g->next = tmp;
}

static int population(const Grid *g) {
    int p = 0;
    for (int i = 0; i < g->w * g->h; i++) p += g->cur[i];
    return p;
}

static void print_grid(const Grid *g) {
    for (int y = 0; y < g->h; y++) {
        for (int x = 0; x < g->w; x++) putchar(g->cur[y * g->w + x] ? '#' : '.');
        putchar('\n');
    }
}

int main(int argc, char **argv) {
    int w = argc > 1 ? atoi(argv[1]) : 40;
    int h = argc > 2 ? atoi(argv[2]) : 20;
    int gens = argc > 3 ? atoi(argv[3]) : 50;
    if (w < 3 || h < 3 || gens < 0) { fprintf(stderr, "Parametres invalides\n"); return 1; }
    srand((unsigned)time(NULL));
    Grid g = grid_new(w, h);
    grid_random(&g, 0.3);
    for (int i = 0; i < gens; i++) step(&g);
    print_grid(&g);
    printf("Generation %d, population : %d\n", gens, population(&g));
    grid_free(&g);
    return 0;
}
