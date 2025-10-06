#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "command.h"
#include "ppm.h"

void showBanner() {
    printf("Application de traitement d'images Portable PixMap (PPM).\n");
}

void showPrompt() {
    printf("ppmviewer > ");
}

void executeCommand(char *command, char *args[]) {
  if (strcmp(command, "size") == 0) {
        if (args[1]) {
            PPMImage *img = readPPM(args[1]);
            if (img) {
                printf("%d x %d\n", img->width, img->height);
                freePPM(img);
            } else {
                printf("fichier non trouvé\n");
            }
        } 
    }
    else if (strcmp(command, "dom") == 0) {
        if (args[1] && args[2] && args[3]) {
            PPMImage *img = readPPM(args[3]);
            if (img) {
                char color = args[1][0]; 
                int value = atoi(args[2]);
                char output[MAX_FILENAME];
                snprintf(output, sizeof(output), "%s_dom.ppm", args[3]);
                applyDominantColor(img, color, value, output);
                freePPM(img);
            } else {
                printf("fichier non trouvé\n");
            }
        } 
    }
    else if (strcmp(command, "gris") == 0) {
        // gris fichier.ppm
        if (args[1]) {
            PPMImage *img = readPPM(args[1]);
            if (img) {
                char output[MAX_FILENAME];
                snprintf(output, sizeof(output), "%s_gris.ppm", args[1]);
                convertToGrayscale(img, output);
                freePPM(img);
            } else {
                printf("fichier non trouvé\n");
            }
        }
    }
    else if (strcmp(command, "neg") == 0) {
        // neg fichier.ppm fichier_resultat.ppm
        if (args[1] && args[2]) {
            PPMImage *img = readPPM(args[1]);
            if (img) {
                applyNegative(img, args[2]); // appel à la fonction negative
                freePPM(img);
            } else {
                printf("fichier non trouvé\n");
            }
        } else {
            printf("usage: neg <infile.ppm> <outfile.ppm>\n");
        }
    }
    else if (strcmp(command, "cut") == 0) {
        // cut fichier.ppm l1 l2 c1 c2 resultat.ppm
        if (args[1] && args[2] && args[3] && args[4] && args[5] && args[6]) {
            int l1 = atoi(args[2]);
            int l2 = atoi(args[3]);
            int c1 = atoi(args[4]);
            int c2 = atoi(args[5]);
            PPMImage *img = readPPM(args[1]);
            if (img) {
                if (isValidCoordinates(img, l1, l2, c1, c2)) {
                    PPMImage *cropped = cropImage(img, l1, l2, c1, c2);
                    if (cropped) {
                        if (writePPM(args[6], cropped)) {
                            printf("opération effectuée\n");
                        } else {
                            printf("erreur écriture\n");
                        }
                        freePPM(cropped);
                    } else {
                        printf("erreur découpage\n");
                    }
                } else {
                    printf("valeurs de découpage invalides\n");
                }
                freePPM(img);
            } else {
                printf("fichier non trouvé\n");
            }
        } 
    }
    else if (strcmp(command, "fil") == 0) {
        //fil infile.ppm outfile.ppm
        if (args[1] && args[2]) {
            PPMImage *img = readPPM(args[1]);
            if (img) {
                applyMedianFilter(img, args[2]); //  execute le filtre médian
                freePPM(img);
            } else {
                printf("fichier non trouvé\n");
            }
       
    }
}
    else if (strcmp(command, "quit") == 0) {
        printf("Fermeture du programme.\n");
        exit(0);
    }
    else {
        printf("Commande non reconnue\n");
    }
}
