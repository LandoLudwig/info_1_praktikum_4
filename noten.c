//
// Created by Phil on 10.12.26.
//

#include "noten.h"

#include <stdio.h>
#include <stdlib.h>
#include <tgmath.h>

#include "reader.h"

void notengen(double noten[], int n, int streng) {

    switch (streng) {
        case 0:
            for (int i = 0; i < n; i++) {
                noten[i] = 1.0 + 4.0 * (double) rand() / RAND_MAX;
            }
            break;

        case 1:
            for (int i = 0; i < n; i++) {
                noten[i] = 1.0 + floor(41 * (double) rand() / RAND_MAX) / 10 ;
            }
            break;

        case 2: {
            double noten_choice[] = {
                1.0, 1.3, 1.7,
                2.0, 2.3, 2.7,
                3.0, 3.3, 3.7,
                4.0, 4.3, 4.7,
                5.0
                };

            int anzahl = sizeof(noten_choice) / sizeof(noten[0]);

            for (int i = 0; i < n; i++) {
                noten[i] = noten_choice[rand() % anzahl];
            }
            }
            break;
        case 3:
            for (int i = 0; i < n; i++) {
                noten[i] = 1.0 + floor(5.0 * (double) rand() / RAND_MAX);
            }
    }
}

void notenread(double noten[], int n, int streng) {
    for (int i = 0; i < n; i++) {
        read_note(&noten[i], streng);
    }
}

double minimum(const double noten[], int n) {
    int min = 0;
    for (int i = 0; i < n; i++) {
        if (noten[i] < noten[min]) {
            min = i;
        }
    }
    return noten[min];
}

double maximum(const double noten[], int n) {
    int max = 0;
    for (int i = 0; i < n; i++) {
        if (noten[i] > noten[max]) {
            max = i;
        }
    }
    return noten[max];
}

double mittelwert(const double noten[], int n) {
    double sum = 0;
    for (int i = 0; i < n; i++) {
        sum += noten[i];
    }
    return sum/n;
}

void histogram(const double noten[], int n) {
    int counter[5];
    for (int i = 0; i < 5; i++) {
        counter[i] = 0;
        for (int j = 0; j < n; j++) {
            if ((double)i + 0.5 <= noten[j] && (double)i + 1.5 > noten[j]) {
                counter[i]++;
            }
        }
    }

    for (int i = 0; i < 5; i++) {
        printf("%1d.%1d - %1d.%1d | ", i + (i == 0), 5 - 5*((i + 1) == 1), i + 1, 5 - 5*((i + 1) == 5));
        for (int j = 0; j < counter[i]; j++) {
            printf("*");
        }
        printf("\n");
    }
}

void bubble_sort(double a[], int n) {
    double temp = 0;
    int switched = 0;
    for (int i = 0; i < n-1; i++) {
        switched = 0;
        for (int j = 0; j < n-i-1; j++) {
            if (a[j] > a[j+1]) {
                temp = a[j];
                a[j] = a[j+1];
                a[j+1] = temp;
                switched = 1;
            }
        }
        if (switched == 0) {
            break;
        }
    }
}

int binaere_suche(const double a[], int n, double gesucht) { // Index oder -1
    int links = 0;
    int rechts = n-1;
    int mitte = 0;

    do {
        mitte = (links + rechts) / 2;
        if (gesucht == a[mitte]) {
            return mitte;
        }
        if (a[mitte] < gesucht) {
            links = mitte + 1;
            continue;
        }
        rechts = mitte - 1;
    } while (links <= rechts);

    return -1;
}

void noten_printer(const double noten[], int n, int streng) {
    char temp_text[] = "%1.1lf, ";

    switch (streng) {
        case 0:
            temp_text[3] = '9';
            break;

        case 1:
            temp_text[3] = '1';
            break;

        case 2:
            temp_text[3] = '1';
            break;

        case 3:
            temp_text[3] = '0';
            break;

        default:
            temp_text[3] = '2';
            printf("Wait thats illegal!");
    }

    for (int i = 0; i < n-1; i++) {
        printf(temp_text, noten[i]);
        if (i % 10 == 9) printf("\n");
    }
    temp_text[6] = ' ';
    printf(temp_text, noten[n-1]);
    printf("\n");
}