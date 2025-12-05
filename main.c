
//
//  main.c
//  labb 3
//
//  Created by Lukas Tidén Jonsson on 2025-12-03.
//

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "lotto.h"

int main(int argc, char *argv[]) {
    FILE *fp = NULL; // FILPEKAREN SOM ANVÄNDS FÖR ATT ÖPPNA/SKRIVA/LÄSA FILER
    int val, rad[7];
    char filnamn[] = "lottorader.txt";
    char saveVal; // ANVÄNDARENS VAL OM MAN SKA SPARA TILL FIL ELLER INTE!!!!

    //starta en gång med random
    srand((unsigned)time(NULL));

    while (1) { //evig loop tills man avbryter
        printf("\n1. Generera lottorad\n");
        printf("2. Läs alla lottorader från fil\n");
        printf("3. Avsluta\n");
        printf("Val: ");
        // försöker att läsa in menyval, om det inte går så rensar vi
        if (scanf("%d", &val) != 1) {
            int c; printf("Ogiltigt val, försök igen.\n");
            while ((c = getchar()) != '\n' && c != EOF) ; //rensar jao
            continue;
        }

        if (val == 1) {
            int antal, i;
            printf("Ange önskat antal lottorader: ");
            if (scanf("%d", &antal) != 1 || antal <= 0 || antal > 35) {
                int c; printf("Ogiltigt antal, går tbaks till menyn.\n");
                while ((c = getchar()) != '\n' && c != EOF) ;
                continue;
            }

            printf("Vill du spara raderna till fil? (j/n): ");
            if (scanf(" %c", &saveVal) != 1) { //läser in ja nej för att spara
                int c; while ((c = getchar()) != '\n' && c != EOF) ;
                saveVal = 'n'; //default om det failar (checka felhantering helt maxad)
            }

            if (saveVal == 'j' || saveVal == 'J') {
                fp = fopen(filnamn, "a+");
                if (fp == NULL) {
                    printf("Fel vid filöppning, kommer ej kunna spara.\n");
                }
            } else {
                fp = NULL;
            }
            //loopa o generera så många som användaren skrivit
            for (i = 0; i < antal; i++) {
                slumpa(rad);
                skriv(rad);
                if (fp != NULL) save(fp, rad);
            }

            if (fp != NULL) {
                fclose(fp);
                printf("Raderna sparade i filen '%s'.\n", filnamn); //stäng filen om den var öppen o sånt
            }

        } else if (val == 2) {
            fp = fopen(filnamn, "r");
            if (fp == NULL) {
                printf("Ingen fil att läsa.\n");
            } else {
                readfile(fp);
                fclose(fp);
            }
        } else if (val == 3) {
            printf("Avslutar...\n");
            break;
        } else {
            printf("Fel val, försök igen!\n");
        }
    }

    return 0;
}


//motivation, hade egentligen kanske varit bättre med strukturerad och enklare men kom på lite för sent o sånt heheh
