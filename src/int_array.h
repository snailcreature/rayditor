#ifndef INT_ARRAY_H
#define INT_ARRAY_H
#include <raylib.h>

typedef struct {
    unsigned int length;
    unsigned int capacity;
    int         *elements;
} GrowableArrayInt;

GrowableArrayInt GrowableArrayInt_new();

void GrowableArrayInt_push(GrowableArrayInt *array, int element);

int GrowableArrayInt_pop(GrowableArrayInt *array);

void GrowableArrayInt_swapDelete(GrowableArrayInt *array, unsigned int index);

int GrowableArrayInt_get(GrowableArrayInt *array, unsigned int index);

void GrowableArrayInt_set(GrowableArrayInt *array,
                          unsigned int      index,
                          int               value);

void GrowableArrayInt_free(GrowableArrayInt *array);

#endif // !INT_ARRAY_H
