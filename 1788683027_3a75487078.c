#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Design Pattern: Singleton

typedef struct {
    int *data;
    int size;
    int index;
} Iterator;

Iterator* createIterator(int size) {
    Iterator *iter = (Iterator*)malloc(sizeof(Iterator));
    iter->data = (int*)malloc(size * sizeof(int));
    iter->size = size;
    iter->index = 0;
    return iter;
}

int hasNext(Iterator *iter) {
    return iter->index < iter->size;
}

int next(Iterator *iter) {
    if (iter->index >= iter->size) {
        printf("Error: No more elements\n");
        exit(1);
    }
    return iter->data[iter->index++];
}

void destroyIterator(Iterator *iter) {
    free(iter->data);
    free(iter);
}

int main() {
    srand(time(NULL));
    int size = rand() % MAX + 1;
    int *array = (int*)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        array[i] = rand() % MAX + 1;
    }

    Iterator *iter = createIterator(size);
    for (int i = 0; i < size; i++) {
        iter->data[i] = array[i];
    }

    printf("Iterator Elements:\n");
    while (hasNext(iter)) {
        printf("%d ", next(iter));
    }
    printf("\n");

    destroyIterator(iter);
    free(array);

    return 0;
}