#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int *array;
    int size;
} Array;

void* cloneArray(void* source) {
    Array *src = (Array *)source;
    Array *dest = (Array *)malloc(sizeof(Array));
    dest->array = (int *)malloc(src->size * sizeof(int));
    for (int i = 0; i < src->size; i++) {
        dest->array[i] = src->array[i];
    }
    dest->size = src->size;
    return dest;
}

void deleteArray(void* array) {
    Array *arr = (Array *)array;
    free(arr->array);
    free(arr);
}

int compareArrays(void* a, void* b) {
    Array *arr1 = (Array *)a;
    Array *arr2 = (Array *)b;
    if (arr1->size != arr2->size) return 0;
    for (int i = 0; i < arr1->size; i++) {
        if (arr1->array[i] != arr2->array[i]) return 0;
    }
    return 1;
}

int main() {
    srand(time(0));
    Array *original = (Array *)malloc(sizeof(Array));
    original->array = (int *)malloc(MAX * sizeof(int));
    original->size = rand() % MAX;
    for (int i = 0; i < original->size; i++) {
        original->array[i] = rand() % 100;
    }

    Array *clone = (Array *)cloneArray(original);
    if (compareArrays(original, clone)) {
        printf("Original and clone are equal\n");
    } else {
        printf("Original and clone are not equal\n");
    }

    deleteArray(original);
    deleteArray(clone);

    return 0;
}