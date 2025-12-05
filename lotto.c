
/*
 * lotto.c
 * Funktioner för att generera, skriva och spara lottorader.
 * Använder enkel textfil (en rad per lottorad) för lagring.
 */
//
//  lotto.c
//  labb 3
//
//  Created by Lukas Tidén Jonsson on 2025-12-03.
//

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "lotto.h"

void slumpa(int a[])
{
   
    int array[35], i, tal, slask;

    //fyller array med 35 
    for(i = 0; i < 35; i++)
        array[i] = i + 1;

    //blanda lite så d blir lite random o sånt
    for(i = 0; i < 35; i++)
    {
        tal = rand() % (35 - i);
        slask = array[34 - i];
        array[34 - i] = array[tal];
        array[tal] = slask;
    }

    //kopiera de första 7 raderna
    for(i = 0; i < 7; i++)
        a[i] = array[i];
}
    //skriver ut deeen .d
void skriv(int a[])
{
    int i;
    //skriver ut en lottorad
    for(i = 0; i < 7; i++)
        printf("%d ", a[i]);
    printf("\n");
}

    // öppna filen
FILE *openfil(FILE *fp, char namn[])
{
    if((fp = fopen(namn, "a+")) == NULL)
    {
        // lite felhantering o sånt
        printf("Fel vid filöppning\n");
        return NULL;
    }
    return fp;
}
    // skriver en lottorad till fil
void save(FILE *fp, int a[])
{
    int i;
    //en rad med 7 och ett litet mellanslag efter så d blir fint
    for(i = 0; i < 7; i++)
        fprintf(fp, "%d ", a[i]);
    fprintf(fp, "\n");
}
    // läser lottorader från fil och skriver ut dem
void readfile(FILE *fp)
{
     //läser från fil och skriver de i 7 per rad
    int tal;
    int count = 0;
    while(fscanf(fp, "%d", &tal) == 1)
    {
        printf("%d ", tal);
        count++;
        if(count % 7 == 0)
            printf("\n");
    }
    if(count % 7 != 0)
        printf("\n");
}
