#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct {
    int* data;
    int size;
    int current_index;
    int* next;
} Iterator;

Iterator* createIterator(int size) {
    Iterator* iter = (Iterator*)malloc(sizeof(Iterator));
    iter->data = (int*)malloc(size * sizeof(int));
    iter->size = size;
    iter->current_index = 0;
    iter->next = (int*)malloc(sizeof(int));
    *iter->next = 0;
    return iter;
}

int hasNext(Iterator* iter) {
    return iter->current_index < iter->size;
}

int next(Iterator* iter) {
    int value = iter->data[iter->current_index];
    iter->current_index++;
    if (iter->current_index == iter->size) {
        *iter->next = value;
    }
    return value;
}

void freeIterator(Iterator* iter) {
    free(iter->data);
    free(iter->next);
    free(iter);
}

int main() {
    srand(time(NULL));
    int* array = (int*)malloc(SIZE * sizeof(int));
    for (int i = 0; i < SIZE; i++) {
        array[i] = rand() % 100;
    }

    Iterator* iter = createIterator(SIZE);
    for (int i = 0; i < SIZE; i++) {
        iter->data[i] = array[i];
    }

    printf("Iterator values: ");
    while (hasNext(iter)) {
        printf("%d ", next(iter));
    }
    printf("\n");

    freeIterator(iter);
    free(array);
    return 0;
}