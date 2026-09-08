#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *data;
    int size;
} Array;

typedef struct {
    Array *array;
    int index;
} Iterator;

Iterator* createIterator(Array *array) {
    Iterator *iter = (Iterator*)malloc(sizeof(Iterator));
    iter->array = array;
    iter->index = 0;
    return iter;
}

int hasNext(Iterator *iter) {
    return iter->index < iter->array->size;
}

int next(Iterator *iter) {
    if (iter->index < iter->array->size) {
        return iter->array->data[iter->index++];
    }
    return -1;
}

void destroyIterator(Iterator *iter) {
    free(iter);
}

void shuffleArray(Array *array) {
    srand(time(NULL));
    for (int i = array->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = array->data[i];
        array->data[i] = array->data[j];
        array->data[j] = temp;
    }
}

int main() {
    Array array;
    array.data = (int*)malloc(ARRAY_SIZE * sizeof(int));
    array.size = ARRAY_SIZE;

    for (int i = 0; i < ARRAY_SIZE; i++) {
        array.data[i] = i + 1;
    }

    shuffleArray(&array);

    Iterator *iter = createIterator(&array);

    while (hasNext(iter)) {
        printf("%d ", next(iter));
    }

    destroyIterator(iter);
    free(array.data);

    return 0;
}