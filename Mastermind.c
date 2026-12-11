/*
 * NUMP1 - Projet Mastermind
 * Base de code fournie
 *
 * Compilation : gcc -Wall -o mastermind mastermind.c
 * Utilisation : ./mastermind              (propositions au clavier)
 *               ./mastermind game_1.txt   (deroule lu depuis un fichier)
 */
 
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//Can be modified
#define VALUE    6    
#define PIN      4     
#define CHANCES  12    

void compute_result(char* solution, char* proposition, char* result) {
    int X_amount = 0;
    int ignore[PIN] = {};
    int O_amount = 0;
    for (int i=0; i<PIN; i++) {
        if (solution[i] == proposition[i]) {
            X_amount += 1;
            ignore[i] = 1;
        }
    }
    for (int i=0; i<PIN; i++) {
        if (ignore[i] == 0) {
            for (int j=0; j<PIN; j++) {
                if (solution[j] == proposition[i]) {
                    O_amount += 1;
                }
            }
        }
    }
    for (int i=0; i<PIN; i++) {
        if (X_amount != 0) {
            result[i] = 'X';
            X_amount -= 1;
        }
        else if (O_amount != 0) {
            result[i] = 'Y';
            O_amount -= 1;
        }
        else {
            result[i] = '_';
        }
    }
}


int main(int argc, char* argv[]) {

    char solution[PIN+1] = "";
    char proposition[PIN+1] = "";
    char result[PIN+1] = ""; // ex : "XO__" (X, then the O, then the _)
    FILE* input = stdin; //read on standard input (keyboard)
    
    if (argc > 1) { //If filename specified
        input = fopen(argv[1],"r");
        if (!input) {
            printf("File incorrect %s\n", argv[1]);
            return 1;
        }
    }
    
    //Reading solution
    // TODO 2.5 : with the keyboard, replace by a random solution
    // TODO 2.3 : what happen if the line has more than PIN characters?
    if (fscanf(input, "%s", solution) != 1) {
        fprintf(stderr, "Error: missing solution\n");
        return 1;
    }
    printf("Solution: %s\n", solution);

    for (int i=0; i<CHANCES; i++) {
    
        // fscanf returns the number of read elements: stop at the end of file
        
        // TODO 2.3: Verification of proposition. If not valid, ask again
        int proposition_invalide = 1;
        while (proposition_invalide) {
            if (fscanf(input, "%s", proposition) != 1) {
                break;
            }
            proposition_invalide = 0;
            if (proposition[PIN] != '\0') {
                    printf("Proposition invalide, veuillez entrer une nouvelle proposition :");
                    proposition_invalide = 1;
                    break;
            }
            printf("Proposition : %s\n", proposition);
            for (int j = 0; j < PIN; j++) {
                if (proposition[j] < 48 || proposition[j] > VALUE + 48) {
                    printf("Proposition invalide, veuillez entrer une nouvelle proposition : ");
                    proposition_invalide = 1;
                    break;
                }
            }
        }
        //...

        if (argc > 1) {
            //Read from file
            if (fscanf(input, "%s", result) != 1) {
                break;
            }
            printf("Result (file) : %s\n", result);
        }
        else {
            char* result;
        }
        // TODO 2.4: compute the result yourself and display it
        //           compute_result(solution, proposition, result);
        //           Compare it to the result in the file.
        compute_result(solution, proposition, result);

        // TODO 2.2: if the result is "XXXX", the game is won
        if (strcmp(result, "XXXX") == 0){
            printf("You Won !");
            break;
        }
        printf("%s\n", result);
    }


    if (argc>1) {
        fclose(input);
    }
    return 0;
}