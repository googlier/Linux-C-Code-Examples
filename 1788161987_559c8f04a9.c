#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int numbers[MAX_NUM];
    int size;
} Array;

typedef struct {
    Array *array;
    int index;
} Iterator;

Array* create_array() {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->size = 0;
    return arr;
}

void add_number(Array *arr, int num) {
    if (arr->size < MAX_NUM) {
        arr->numbers[arr->size++] = num;
    }
}

Iterator* create_iterator(Array *arr) {
    Iterator *iter = (Iterator*)malloc(sizeof(Iterator));
    iter->array = arr;
    iter->index = 0;
    return iter;
}

int has_next(Iterator *iter) {
    return iter->index < iter->array->size;
}

int next(Iterator *iter) {
    if (iter->index < iter->array->size) {
        return iter->array->numbers[iter->index++];
    }
    return -1; // Return -1 if no more elements
}

void shuffle_array(Array *arr) {
    srand(time(NULL));
    for (int i = arr->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr->numbers[i];
        arr->numbers[i] = arr->numbers[j];
        arr->numbers[j] = temp;
    }
}

int main() {
    Array *array = create_array();
    for (int i = 0; i < 10; i++) {
        add_number(array, i + 1);
    }

    printf("Original array:\n");
    Iterator *iter = create_iterator(array);
    while (has_next(iter)) {
        printf("%d ", next(iter));
    }
    printf("\n");

    shuffle_array(array);

    printf("Shuffled array:\n");
    iter = create_iterator(array);
    while (has_next(iter)) {
        printf("%d ", next(iter));
    }
    printf("\n");

    free(array);
    free(iter);

    return 0;
}