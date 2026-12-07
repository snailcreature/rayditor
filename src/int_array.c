#ifndef INT_ARRAY_C
#define INT_ARRAY_C

#include <raylib.h>

typedef struct {
    unsigned int length;
    unsigned int capacity;
    int         *elements;
} GrowableArrayInt;

GrowableArrayInt GrowableArrayInt_new() {
    return (GrowableArrayInt){
        .length   = 0,
        .capacity = 8,
        .elements = (int *)MemAlloc(8 * sizeof(int)),
    };
}

void GrowableArrayInt_push(GrowableArrayInt *array, int element) {
    if (array->length == array->capacity) {
        array->capacity *= 2;
        array->elements =
            (int *)MemRealloc(array->elements, array->capacity * sizeof(int));
    }
    array->elements[array->length++] = element;
}

int GrowableArrayInt_pop(GrowableArrayInt *array) {
    if (array->length == 0) {
        return 0;
    }
    array->length--;
    return array->elements[array->length + 1];
}

void GrowableArrayInt_swapDelete(GrowableArrayInt *array, unsigned int index) {
    if (index >= array->length) {
        return;
    }
    int tmp                = array->elements[array->length--];
    array->elements[index] = tmp;
}

int GrowableArrayInt_get(GrowableArrayInt *array, unsigned int index) {
    if (index >= array->length) {
        return 0;
    }

    return array->elements[index];
}

void GrowableArrayInt_set(GrowableArrayInt *array,
                          unsigned int      index,
                          int               value) {
    if (index >= array->length) {
        return;
    }

    array->elements[index] = value;
}

void GrowableArrayInt_free(GrowableArrayInt *array) {
    MemFree(array->elements);
    array->capacity = 0;
    array->length   = 0;
}

#endif /* ifndef INT_ARRAY_C */
