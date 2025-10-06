#ifndef PPM_H
#define PPM_H

#define MAX_FILENAME 256
#define MAX_LINE 1024

/* macros portables pour min/max (MSVC __min/__max remplacés) */
#define MIN(a,b) ((a) < (b) ? (a) : (b))
#define MAX(a,b) ((a) > (b) ? (a) : (b))

typedef struct {
    unsigned char r, g, b;
} Pixel;

typedef struct {
    char version[3];
    int width;
    int height;
    int max_color;
    Pixel **pixels;
} PPMImage;

// Fonctions de base 
PPMImage* readPPM(const char *filename);
int writePPM(const char *filename, PPMImage *img);
void freePPM(PPMImage *img);

// Opérations de manipulation 
void applyDominantColor(PPMImage *img, char color, int value, const char *output_filename);
void convertToGrayscale(PPMImage *img, const char *output_filename);
void applyNegative(PPMImage *img, const char *output_filename);
void getImageSize(PPMImage *img, int *width, int *height);
PPMImage* cropImage(PPMImage *img, int l1, int l2, int c1, int c2);
void applyMedianFilter(PPMImage *img, const char *output_filename);

// Utilitaires
int isValidCoordinates(PPMImage *img, int l1, int l2, int c1, int c2);
unsigned char getMedian(unsigned char values[], int count);

#endif 
