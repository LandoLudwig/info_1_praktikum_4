#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "reader.h"
#include "noten.h"
#include "caesar.h"

void menue(void) {
    int streng = 1;
    double noten[100];
    int n = 0;
    int array_status = EMPTY;
    int menueitem = 0;
    double temp = 0;
    int k = 0;

    do {
        printf("Menü:\n "
               "1) Noten generieren       2) Noten eingeben           3) Minimum bestimmen    4) Maximum bestimmen \n "
               "5) Mittelwert bestimmen   6) Histogramm ausgeben      7) Noten sortieren      8) Binäre Suche\n "
               "9) Noten Volltest        10) Caesar-Verschlüsselung  11) Beenden\n");
        
        read_valid(&menueitem, TYPE_INT);

        if (array_status == EMPTY &&
            (menueitem > 2 && menueitem < 9)) {
            printf("Bitte erst Noten generieren oder eingeben.\n");
            continue;
        }

        switch (menueitem) {

            case 1:
                printf("Wie viele Noten sollen generiert werden? \n");
                read_space(&n, TYPE_INT, 1, sizeof(noten)/sizeof(noten[0]));
                notengen(noten, n, streng);
                printf("Folgende Noten wurden generiert: \n");
                noten_printer(noten, n, streng);
                array_status = GENERATED;
                break;

            case 2:
                printf("Wie viele Noten wollen Sie eingeben? \n");
                read_space(&n, TYPE_INT, 1, sizeof(noten)/sizeof(noten[0]));
                notenread(noten, n, streng);
                printf("Folgende Noten wurden eingegeben: \n");
                noten_printer(noten, n, streng);
                array_status = GENERATED;
                break;

            case 3:
                if (array_status == SORTED) {
                    temp = noten[0];
                } else {
                    temp = minimum(noten, n);
                }
                printf("Die beste Note ist %1.2lf.\n", temp);
                break;

            case 4:
                if (array_status == SORTED) {
                    temp = noten[n-1];
                } else {
                    temp = maximum(noten, n);
                }
                printf("Die schlechteste Note ist %1.2lf.\n", temp);
                break;

            case 5:
                printf("Der Mittelwert der Noten ist %1.2lf.\n", mittelwert(noten, n));
                break;

            case 6:
                printf("Das Histogramm: \n");
                histogram(noten, n);
                break;

            case 7:
                bubble_sort(noten, n);
                printf("Die sortierten Noten: \n");
                noten_printer(noten, n, streng);
                array_status = SORTED;
                break;

            case 8:
                if (array_status == GENERATED) {
                    bubble_sort(noten, n);
                    array_status = SORTED;
                }
                double gesuchte_note = 0;
                printf("Welche Note soll geuscht werden? \n");
                read_note(&gesuchte_note, streng);
                int index = binaere_suche(noten, n, gesuchte_note);

                if (index == -1) {
                    printf("Die Note %1.2lf ist nicht Vorhanden.\n" , gesuchte_note);
                    break;
                }
                printf("Die Note %1.2lf ist an der Stelle %d in der Liste.\n", gesuchte_note, index + 1);
                break;

            case 9:
                n = 100;
                notengen(noten, n, streng);
                printf("Folgende Noten wurden generiert: \n");
                noten_printer(noten, n, streng);
                //array_status = GENERATED;
                printf("Die beste Note ist %1.2lf.\n", minimum(noten, n));
                printf("Die schlechteste Note ist %1.2lf.\n", maximum(noten, n));
                printf("Der Mittelwert der Noten ist %1.2lf.\n", mittelwert(noten, n));
                printf("Das Histogramm: \n");
                histogram(noten, n);
                bubble_sort(noten, n);
                printf("Die sortierten Noten: \n");
                noten_printer(noten, n, streng);
                array_status = SORTED;
                printf("Die beste Note ist %1.2lf.\n", noten[0]);
                printf("Die schlechteste Note ist %1.2lf.\n", noten[n-1]);
                printf("Der Mittelwert der Noten ist %1.2lf.\n", mittelwert(noten, n));
                printf("Suche nach den Noten 1.0, 2.0, 3.0, 4.0 und 5.0 \n");
                for (int gesuchte_note_i = 1; gesuchte_note_i < 6; gesuchte_note_i++) {
                    int index_test = binaere_suche(noten, n, gesuchte_note_i);
                    if (index_test == -1) {
                        printf("Die Note %1.2lf ist nicht Vorhanden.\n" , (double)gesuchte_note_i);
                    } else {
                        printf("Die Note %1.2lf ist an der Stelle %d in der Liste.\n", (double)gesuchte_note_i, index_test + 1);
                    }
                }
                break;

            case 11:
                printf("Goodbye");
                break;

            case 10:
                printf("Wähle die Verschiebung der Caesar Chiffre: \n");
                read_space(&k, TYPE_INT, 1, 26);
                printf("Bitte den zu verschlüsselnden Text eingeben\n");
                char text[100];
                //read_ceasar(text);
                read_valid(text, TYPE_STRING, sizeof(text));
                verschluessele(text, k);
                printf("Der verschlüsselte Text lautet: \n");
                printf("%s", text);
                printf("\n");
                printf("Entschlüsseln mit k=%d \n", 26 - k);
                break;

            case 42:
                if (streng == 3) {
                    streng = 0;
                } else {
                    streng++;
                }

                switch (streng) {
                    case 0:
                        printf("Lasse Noten der Form x.xxxxxxxxx zu!\n");
                        break;
                    case 1:
                        printf("Lasse nur Noten der Form x.x zu!\n");
                        break;
                    case 2:
                        printf("Lasse nur Noten der Form x.0 x.3 x.7 zu!\n");
                        break;
                    case 3:
                        printf("Lasse nur Noten der Form x.0 zu!\n");
                        break;
                    default:
                        break;

                }
                array_status = EMPTY;
                break;

            default:
                printf("Das ist keiner der Menüpunkte.\n");
        }

    } while (menueitem != 11);
}

int main(void) {
    srand((unsigned int) time(NULL));
    menue();
}
