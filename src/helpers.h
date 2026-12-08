#ifndef HELPERS_H
#define HELPERS_H

#include <raylib.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

typedef struct IntArray {
    int  length;
    int  capacity;
    int *elements;
} IntArray;

IntArray NewIntArray(int capacity);

int IntArray_Get(IntArray *array, int i);

int IntArray_Push(IntArray *array, int element);

int IntArray_Pop(IntArray *array);

int IntArray_SwapDelete(IntArray *array, int index);

typedef struct {
    char  *chars;
    size_t length;
} String;

void PrintChars(String string);

#endif // !HELPERS_H
