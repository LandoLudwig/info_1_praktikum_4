//
// Created by Phil on 10.12.26.
//

#include "caesar.h"
#include "ctype.h"

void verschluessele(char text[], int k) {
    for (int i = 0; text[i] != '\0'; i++) {
        if (isalpha(text[i])) {
            if (isupper(text[i])) {
                text[i] = (text[i] - 65 + k) % 26 + 65;
            } else {
                text[i] = (text[i] - 97 + k) % 26 + 97;
            }
        }
    }
} 