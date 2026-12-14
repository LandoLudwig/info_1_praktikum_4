//
// Created by Phil on 19.11.26.
//


#ifndef PRAKTIKUM_3_READER_H
#define PRAKTIKUM_3_READER_H

#include <stddef.h>

typedef enum {
    TYPE_INT,
    TYPE_FLOAT,
    TYPE_DOUBLE,
    TYPE_STRING
} DataType;

int reader(void *variable, DataType type, size_t size);

void read_valid(void *variable, DataType type, ...);

void read_space(void *variable, DataType type, double lower, double upper);

void read_note(double *note, int streng);

void read_ceasar(void *variable);

#endif //PRAKTIKUM_3_READER_H
