#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "ppm.h"

PPMImage* readPPM(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("fichier non trouvé\n");
        return NULL;
    }

    PPMImage *img = (PPMImage*)malloc(sizeof(PPMImage));
    if (!img) {
        fclose(file);
        return NULL;
    }

    char token[MAX_LINE];
    // Lecture de la version
    while (fgets(token, sizeof(token), file)) {
        if (token[0] == '#') continue;
        if (sscanf(token, "%2s", img->version) == 1) 
        break;
    }

     // Lecture des dimensions
    while (fgets(token, sizeof(token), file)) {
        if (token[0] == '#') continue;
        if (sscanf(token, "%d %d", &img->width, &img->height) == 2) 
        break;
    }

   // Lecture de la valeur maximale
    while (fgets(token, sizeof(token), file)) {
        if (token[0] == '#') continue;
        if (sscanf(token, "%d", &img->max_color) == 1) 
        break;
    }

    if (img->width <= 0 || img->height <= 0) {
        free(img);
        fclose(file);
        return NULL;
    }
 
    // Allocation de la matrice de pixels
    img->pixels = (Pixel**)malloc(img->height * sizeof(Pixel*));
    if (!img->pixels) { free(img); fclose(file); return NULL; }

    for (int i = 0; i < img->height; ++i) {
        img->pixels[i] = (Pixel*)malloc(img->width * sizeof(Pixel));
        if (!img->pixels[i]) {
            for (int j = 0; j < i; ++j) free(img->pixels[j]);
            free(img->pixels);
            free(img);
            fclose(file);
            return NULL;
        }
    }

    // lire pixels 
    for (int i = 0; i < img->height; ++i) {
        for (int j = 0; j < img->width; ++j) {
            int r,g,b;
            // utilisations de fscanf pour ignorer espaces 
            if (fscanf(file, "%d %d %d", &r, &g, &b) != 3) {
                for (int ii = 0; ii <= i; ++ii) free(img->pixels[ii]);
                free(img->pixels);
                free(img);
                fclose(file);
                return NULL;
            }
            img->pixels[i][j].r = (unsigned char)r;
            img->pixels[i][j].g = (unsigned char)g;
            img->pixels[i][j].b = (unsigned char)b;
        }
    }

    fclose(file);
    return img;
}

// écrit une image au format P3
int writePPM(const char *filename, PPMImage *img) {
    FILE *file = fopen(filename, "w");
    if (!file) return 0;
    fprintf(file, "%s\n", img->version);
    fprintf(file, "%d %d\n", img->width, img->height);
    fprintf(file, "%d\n", img->max_color);
    for (int i = 0; i < img->height; ++i) {
        for (int j = 0; j < img->width; ++j) {
            fprintf(file, "%d %d %d", img->pixels[i][j].r, img->pixels[i][j].g, img->pixels[i][j].b);
            if (j < img->width - 1) fprintf(file, " ");
        }
        fprintf(file, "\n");
    }
    fclose(file);
    return 1;
}

// libère la mémoire .ppm
void freePPM(PPMImage *img) {
    if (!img) return;
    for (int i = 0; i < img->height; ++i) free(img->pixels[i]);
    free(img->pixels);
    free(img);
}

// vérifie que l1<l2<=height et c1<c2<=width 
int isValidCoordinates(PPMImage *img, int l1, int l2, int c1, int c2) {
    if (!img) return 0;
    return (l1 < l2 && l2 <= img->height && c1 < c2 && c2 <= img->width);
}

PPMImage* cropImage(PPMImage *img, int l1, int l2, int c1, int c2) {
    if (!img) return NULL;
    int new_h = l2 - l1 + 1;
    int new_w = c2 - c1 + 1;
    PPMImage *res = (PPMImage*)malloc(sizeof(PPMImage));
    if (!res) return NULL;
    strcpy(res->version, img->version);
    res->width = new_w;
    res->height = new_h;
    res->max_color = img->max_color;
    res->pixels = (Pixel**)malloc(new_h * sizeof(Pixel*));
    if (!res->pixels) { free(res); return NULL; }
    for (int i = 0; i < new_h; ++i) {
        res->pixels[i] = (Pixel*)malloc(new_w * sizeof(Pixel));
        if (!res->pixels[i]) {
            for (int j = 0; j < i; ++j) free(res->pixels[j]);
            free(res->pixels);
            free(res);
            return NULL;
        }
        for (int j = 0; j < new_w; ++j) {
            res->pixels[i][j] = img->pixels[(l1-1)+i][(c1-1)+j];
        }
    }
    return res;
}

// crée et écrire le fichier de sortie gris.ppm 
void convertToGrayscale(PPMImage *img, const char *output_filename) {
    if (!img) return;
    PPMImage *res = (PPMImage*)malloc(sizeof(PPMImage));
    if (!res) return;
    strcpy(res->version, img->version);
    res->width = img->width;
    res->height = img->height;
    res->max_color = img->max_color;
    res->pixels = (Pixel**)malloc(img->height * sizeof(Pixel*));
    if (!res->pixels) { free(res); return; }
    for (int i = 0; i < img->height; ++i) {
        res->pixels[i] = (Pixel*)malloc(img->width * sizeof(Pixel));
        if (!res->pixels[i]) { for (int j=0;j<i;++j) free(res->pixels[j]); free(res->pixels); free(res); return; }
        for (int j = 0; j < img->width; ++j) {
            Pixel p = img->pixels[i][j];
            unsigned char gray = (unsigned char)(((int)p.r + (int)p.g + (int)p.b) / 3);
            res->pixels[i][j].r = gray;
            res->pixels[i][j].g = gray;
            res->pixels[i][j].b = gray;
        }
    }
    if (writePPM(output_filename, res)) {
        printf("opération effectuée ; %s créé\n", output_filename);
    } else {
        printf("erreur écriture\n");
    }
    freePPM(res);
}

// crée un fichier négatif 
void applyNegative(PPMImage *img, const char *output_filename) {
    if (!img) return;
    PPMImage *res = (PPMImage*)malloc(sizeof(PPMImage));
    if (!res) return;
    strcpy(res->version, img->version);
    res->width = img->width;
    res->height = img->height;
    res->max_color = img->max_color;
    res->pixels = (Pixel**)malloc(img->height * sizeof(Pixel*));
    if (!res->pixels) { free(res); return; }
    for (int i = 0; i < img->height; ++i) {
        res->pixels[i] = (Pixel*)malloc(img->width * sizeof(Pixel));
        if (!res->pixels[i]) { for (int j=0;j<i;++j) free(res->pixels[j]); free(res->pixels); free(res); return; }
        for (int j = 0; j < img->width; ++j) {
            res->pixels[i][j].r = (unsigned char)(img->max_color - img->pixels[i][j].r);
            res->pixels[i][j].g = (unsigned char)(img->max_color - img->pixels[i][j].g);
            res->pixels[i][j].b = (unsigned char)(img->max_color - img->pixels[i][j].b);
        }
    }
    if (writePPM(output_filename, res)) {
        printf("opération effectuée ; %s créé\n", output_filename);
    } else {
        printf("erreur écriture\n");
    }
    freePPM(res);
}


void applyDominantColor(PPMImage *img, char color, int value, const char *output_filename) {
    if (!img) return;
    PPMImage *res = (PPMImage*)malloc(sizeof(PPMImage));
    if (!res) return;
    strcpy(res->version, img->version);
    res->width = img->width;
    res->height = img->height;
    res->max_color = img->max_color;
    res->pixels = (Pixel**)malloc(img->height * sizeof(Pixel*));
    if (!res->pixels) { free(res); return; }

    for (int i = 0; i < img->height; ++i) {
        res->pixels[i] = (Pixel*)malloc(img->width * sizeof(Pixel));
        if (!res->pixels[i]) { for (int j=0;j<i;++j) free(res->pixels[j]); free(res->pixels); free(res); return; }
        for (int j = 0; j < img->width; ++j) {
            Pixel p = img->pixels[i][j];
            res->pixels[i][j] = p; 

            // déterminer la dominante
            char dom;
            if (p.r >= p.g && p.r >= p.b) dom = 'R';
            else if (p.g >= p.r && p.g >= p.b) dom = 'G';
            else dom = 'B';

            if (dom == toupper((unsigned char)color)) {
                int nr = (int)p.r + value;
                int ng = (int)p.g + value;
                int nb = (int)p.b + value;
                nr = MIN(MAX(nr, 0), res->max_color);
                ng = MIN(MAX(ng, 0), res->max_color);
                nb = MIN(MAX(nb, 0), res->max_color);
                res->pixels[i][j].r = (unsigned char)nr;
                res->pixels[i][j].g = (unsigned char)ng;
                res->pixels[i][j].b = (unsigned char)nb;
            }
        }
    }
    if (writePPM(output_filename, res)) {
        printf("opération effectuée ; %s créé\n", output_filename);
    } 
    freePPM(res);
}

// avoir le median et le tri pars insertion pour <=9 
unsigned char getMedian(unsigned char values[], int count) {
    // tri pars insertion 
    for (int i = 1; i < count; ++i) {
        unsigned char key = values[i];
        int j = i - 1;
        while (j >= 0 && values[j] > key) {
            values[j+1] = values[j];
            --j;
        }
        values[j+1] = key;
    }
    return values[count/2];
}

// filtre median  calcule la médiane 3x3 
void applyMedianFilter(PPMImage *img, const char *output_filename) {
    if (!img) return;
    PPMImage *res = (PPMImage*)malloc(sizeof(PPMImage));
    if (!res) return;
    strcpy(res->version, img->version);
    res->width = img->width;
    res->height = img->height;
    res->max_color = img->max_color;
    res->pixels = (Pixel**)malloc(img->height * sizeof(Pixel*));
    if (!res->pixels) { free(res); return; }
    for (int i = 0; i < img->height; ++i) {
        res->pixels[i] = (Pixel*)malloc(img->width * sizeof(Pixel));
        if (!res->pixels[i]) { for (int j=0;j<i;++j) free(res->pixels[j]); free(res->pixels); free(res); return; }
    }

    unsigned char vals[9];
    for (int i = 0; i < img->height; ++i) {
        for (int j = 0; j < img->width; ++j) {
            // valeur R 
            int count = 0;
            for (int di = -1; di <= 1; ++di) {
                for (int dj = -1; dj <= 1; ++dj) {
                    int ni = i + di;
                    int nj = j + dj;
                    if (ni >= 0 && ni < img->height && nj >= 0 && nj < img->width) {
                        vals[count++] = img->pixels[ni][nj].r;
                    }
                }
            }
            res->pixels[i][j].r = getMedian(vals, count);
            // valeur G
            count = 0;
            for (int di = -1; di <= 1; ++di) {
                for (int dj = -1; dj <= 1; ++dj) {
                    int ni = i + di;
                    int nj = j + dj;
                    if (ni >= 0 && ni < img->height && nj >= 0 && nj < img->width) {
                        vals[count++] = img->pixels[ni][nj].g;
                    }
                }
            }
            res->pixels[i][j].g = getMedian(vals, count);
            // valeur B
            count = 0;
            for (int di = -1; di <= 1; ++di) {
                for (int dj = -1; dj <= 1; ++dj) {
                    int ni = i + di;
                    int nj = j + dj;
                    if (ni >= 0 && ni < img->height && nj >= 0 && nj < img->width) {
                        vals[count++] = img->pixels[ni][nj].b;
                    }
                }
            }
            res->pixels[i][j].b = getMedian(vals, count);
        }
    }

    if (writePPM(output_filename, res)) {
        printf("opération effectuée ; %s créé\n", output_filename);
    } else {
        printf("erreur écriture\n");
    }
    freePPM(res);
}
