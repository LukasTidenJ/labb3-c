//
//  lotto.h
//  labb 3
//
//  Created by Lukas Tidén Jonsson on 2025-12-03.
//

#ifndef LOTTO_H
#define LOTTO_H

#include <stdio.h>
#include <stdlib.h>

//generera lototraden
void slumpa(int a[]);
//skriver en rad
void skriv(int a[]);
//spara en rad till fil
void save(FILE *fp, int a[]);
//läs o skriv
void readfile(FILE *fp);

#endif
