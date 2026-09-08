#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *array;
    int size;
} Array;

typedef struct {
    Array *array;
} Context;

void initializeArray(Array *array) {
    array->array = (int *)malloc(array->size * sizeof(int));
    for (int i = 0; i < array->size; i++) {
        array->array[i] = rand() % 100;
    }
}

void displayArray(Array *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->array[i]);
    }
    printf("\n");
}

void sortArray(Array *array) {
    qsort(array->array, array->size, sizeof(int), (int (*)(const void *, const void *))strcmp);
}

void handle(Context *context) {
    printf("Handling array:\n");
    displayArray(context->array);
    sortArray(context->array);
    printf("Sorted array:\n");
    displayArray(context->array);
}

int main() {
    srand(time(0));
    Array array;
    array.size = ARRAY_SIZE;
    initializeArray(&array);

    Context context;
    context.array = &array;

    handle(&context);

    free(array.array);
    return 0;
}