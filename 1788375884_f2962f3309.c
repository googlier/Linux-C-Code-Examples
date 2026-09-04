#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} Array;

typedef struct {
    Array arr;
} ConcreteAggregate;

typedef struct {
    ConcreteAggregate *aggregate;
    int index;
} Iterator;

Array* createArray(int size) {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->size = size;
    for (int i = 0; i < size; i++) {
        arr->data[i] = rand() % 100;
    }
    return arr;
}

ConcreteAggregate* createConcreteAggregate(int size) {
    ConcreteAggregate *agg = (ConcreteAggregate*)malloc(sizeof(ConcreteAggregate));
    agg->arr = *createArray(size);
    return agg;
}

Iterator* createIterator(ConcreteAggregate *agg) {
    Iterator *iter = (Iterator*)malloc(sizeof(Iterator));
    iter->aggregate = agg;
    iter->index = 0;
    return iter;
}

int hasNext(Iterator *iter) {
    return iter->index < iter->aggregate->arr.size;
}

int next(Iterator *iter) {
    return iter->aggregate->arr.data[iter->index++];
}

int main() {
    srand(time(0));
    ConcreteAggregate *agg = createConcreteAggregate(5);
    Iterator *iter = createIterator(agg);

    while (hasNext(iter)) {
        printf("%d ", next(iter));
    }

    free(iter);
    free(agg);
    return 0;
}