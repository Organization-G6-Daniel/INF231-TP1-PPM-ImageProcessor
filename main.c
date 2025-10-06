#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "command.h"
#include "ppm.h"

#define MAX_INPUT 1024

int main() {
    char input[MAX_INPUT];
    showBanner();
    
    while (1) {
        showPrompt();
        
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }
        
        // Supprimer le saut de ligne
        input[strcspn(input, "\n")] = 0;
        
        if (strlen(input) == 0) continue;
        
        // Tokenisation de la commande
        char *tokens[20]; 
        int token_count = 0;
        char *token = strtok(input, " \t");
        
        while (token != NULL && token_count < 15) {
            tokens[token_count++] = token;
            token = strtok(NULL, " \t");
        }
        tokens[token_count] = NULL;
        
        if (token_count > 0) {
            executeCommand(tokens[0], tokens);
        }
    }
    
    return 0;
}