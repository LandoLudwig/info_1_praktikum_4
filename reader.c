//
// Created by Phil on 19.11.26.
//

#include "reader.h"

#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int reader(void *variable, DataType type, size_t size) {

    char eingabe[(1024)];

    printf("Eingabe: ");

    if (fgets(eingabe, sizeof(eingabe), stdin) == NULL) {
        clearerr(stdin);
        return -1;
    }

    if (strchr(eingabe, '\n') == NULL) {
        int c;

        while ((c = getchar()) != '\n' && c != EOF) {
            // zu lange stdin für eingabe abfangen
        }

        return -2;
    }

    char *endptr;

    switch (type) {

        case TYPE_INT: {
            long wert = strtol(eingabe, &endptr, 10);

            if (endptr == eingabe || (*endptr != '\n' && *endptr != '\0'))
                return 0;

            if (wert < -2147483648L || wert > 2147483647L)
                return 0;

            *(int *)variable = (int)wert;
            break;
        }

        case TYPE_FLOAT: {
            float wert = strtof(eingabe, &endptr);

            if (endptr == eingabe || (*endptr != '\n' && *endptr != '\0'))
                return 0;

            *(float *)variable = wert;
            break;
        }

        case TYPE_DOUBLE: {
            double wert = strtod(eingabe, &endptr);

            if (endptr == eingabe || (*endptr != '\n' && *endptr != '\0'))
                return 0;

            *(double *)variable = wert;
            break;
        }

        case TYPE_STRING: {
            char *wert = (char *)variable;

            eingabe[strcspn(eingabe, "\n")] = '\0';

            if (strlen(eingabe) >= size)
                return -2;

            strcpy(wert, eingabe);
            break;
        }

        default:
            return 0;
    }

    return 1;
}

void read_valid(void *variable, DataType type, ...) {

    va_list argumente;
    va_start(argumente, type);

    size_t size = 0;

    if (type == TYPE_STRING) {
        size = va_arg(argumente, size_t);
    }

    va_end(argumente);

    int limit = 20;
    int read_status = 0;
    int counter = 0;

    do  {
        read_status = reader(variable, type, size);
        if (read_status == 0) {
            printf("Keine akzeptierte Eingabe.\n");
        }
        if (read_status == -1) {
            printf("\nEingabe beendet (EOF).\n");
            counter++;
        }
        if (read_status == -2) {
            printf("Eingabe zu lang!\n");
        }
        if (counter >= limit) {
            printf("Keine akzeptierte Eingabe.\n");
            printf("Limit erreicht!\nBeende Programm...\n");
            exit(1);
        }
    }while (read_status != 1);
}

void read_space(void *variable, DataType type, double lower, double upper) {
    int ispace = 0;

    switch (type) {
        case TYPE_INT: {
            int low = (int)lower;
            int high = (int)upper;
            int wert = 0;
            do {
                read_valid(&wert, type);
                if (wert >= low && wert <= high) {
                    ispace = 1;
                    *(int *)variable = wert;
                    continue;
                }
                printf("Bitte eine Zahl zwischen %d und %d eingeben.\n", low, high);
            }while (ispace != 1);
            break;
        }

        case TYPE_DOUBLE: {
            double wert = 0;
            do {
                read_valid(&wert, type);
                if (wert >= lower && wert <= upper) {
                    ispace = 1;
                    *(double *)variable = wert;
                    continue;
                }
                printf("Bitte eine Zahl zwischen %.0lf und %.0lf eingeben.\n", lower, upper);
            }while (ispace != 1);
            break;
        }

        default:
            printf("Diese Funktion ist noch nicht implementiert... \nGoodbye");
            exit(0);
    }
}

void read_note(double *note, int streng) {
    int note_valid = 0;

    do {
        read_valid(note, TYPE_DOUBLE);
        if (*note < 1 || *note > 5) {
            printf("Nur Noten zwischen 1.0 und 5.0 akzeptiert.\n");
            continue;
        }

        if (streng == 1 && !(fmod(*note*10, 1) == 0 )) {
            printf("Nur Noten der Form x.x akzeptiert.\n");
            continue;
        }

        if (streng == 2 && !(
            fabs(*note * 10 - round(*note * 10)) < 1e-9 &&
            ((int)round(*note * 10) % 10 == 0 ||
             (int)round(*note * 10) % 10 == 3 ||
             (int)round(*note * 10) % 10 == 7)
            )) {
            printf("Nur Noten der Form x.0, x.3, x.7 akzeptiert.\n");
            continue;
        }

        if (streng == 3 && fabs(*note - round(*note)) > 1e-9) {
            printf("Nur Noten der Form x.0 akzeptiert.\n");
            continue;
            }
        
        note_valid = 1;
    } while (note_valid != 1);
}

//void read_ceasar(void *variable) {
//    read_valid(variable, TYPE_STRING, 100);
// }