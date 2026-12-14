//
// Created by Phil on 10.12.26.
//

#ifndef PRAKTIKUM_4_NOTEN_H
#define PRAKTIKUM_4_NOTEN_H

typedef enum {
    EMPTY,
    GENERATED,
    SORTED
} arraystatus;

void notengen(double noten[], int n, int streng);
void notenread(double noten[], int n, int streng);

double minimum(const double noten[], int n);
double maximum(const double noten[], int n);
double mittelwert(const double noten[], int n);

void histogram(const double noten[], int n);

void bubble_sort(double a[], int n);
int binaere_suche(const double a[], int n, double gesucht); // Index oder -1

void noten_printer(const double noten[], int n, int streng);

#endif //PRAKTIKUM_4_NOTEN_H
