#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int* data;
    int size;
} Vector;

typedef struct {
    Vector* vector;
    int index;
} Iterator;

void initVector(Vector* v, int size) {
    v->data = (int*)malloc(size * sizeof(int));
    v->size = size;
    for (int i = 0; i < size; ++i) {
        v->data[i] = rand() % 100;
    }
}

void destroyVector(Vector* v) {
    free(v->data);
}

Iterator* createIterator(Vector* v) {
    Iterator* it = (Iterator*)malloc(sizeof(Iterator));
    it->vector = v;
    it->index = 0;
    return it;
}

int hasNext(Iterator* it) {
    return it->index < it->vector->size;
}

int next(Iterator* it) {
    return it->vector->data[it->index++];
}

void shuffle(Vector* v) {
    srand(time(NULL));
    for (int i = v->size - 1; i > 0; --i) {
        int j = rand() % (i + 1);
        int temp = v->data[i];
        v->data[i] = v->data[j];
        v->data[j] = temp;
    }
}

int main() {
    Vector v;
    initVector(&v, 10);
    Iterator* it = createIterator(&v);
    shuffle(&v);
    
    while (hasNext(it)) {
        printf("%d ", next(it));
    }
    printf("\n");

    destroyVector(&v);
    free(it);
    return 0;
}