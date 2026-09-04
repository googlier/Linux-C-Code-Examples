#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int *array;
    int size;
} Array;

typedef struct {
    Array *array;
} ArrayContext;

void* ArrayBuilder(ArrayContext *context) {
    context->array = (Array*)malloc(sizeof(Array));
    context->array->size = rand() % (MAX - 1) + 2;
    context->array->array = (int*)malloc(context->array->size * sizeof(int));
    for (int i = 0; i < context->array->size; i++) {
        context->array->array[i] = rand() % 1000;
    }
    return context;
}

void ArrayDisplay(Array *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->array[i]);
    }
    printf("\n");
}

void ArraySort(Array *array) {
    for (int i = 0; i < array->size - 1; i++) {
        for (int j = 0; j < array->size - i - 1; j++) {
            if (array->array[j] > array->array[j + 1]) {
                int temp = array->array[j];
                array->array[j] = array->array[j + 1];
                array->array[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(0));
    ArrayContext context;
    ArrayBuilder(&context);
    ArrayDisplay(context.array);
    ArraySort(context.array);
    printf("Sorted Array: ");
    ArrayDisplay(context.array);
    free(context.array->array);
    free(context.array);
    return 0;
}