#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct {
    int *array;
    size_t size;
    size_t capacity;
} SingletonArray;

SingletonArray *singletonArray;

SingletonArray* getSingletonArray() {
    if (singletonArray == NULL) {
        singletonArray = (SingletonArray*)malloc(sizeof(SingletonArray));
        singletonArray->array = (int*)malloc(ARRAY_SIZE * sizeof(int));
        singletonArray->size = 0;
        singletonArray->capacity = ARRAY_SIZE;
    }
    return singletonArray;
}

void addElement(int value) {
    if (singletonArray->size == singletonArray->capacity) {
        singletonArray->capacity *= 2;
        singletonArray->array = (int*)realloc(singletonArray->array, singletonArray->capacity * sizeof(int));
    }
    singletonArray->array[singletonArray->size++] = value;
}

int getElement(size_t index) {
    if (index < singletonArray->size) {
        return singletonArray->array[index];
    }
    return -1;
}

int main() {
    srand(time(NULL));
    SingletonArray *array = getSingletonArray();

    for (int i = 0; i < 20; i++) {
        addElement(rand() % 100);
    }

    printf("Random Element: %d\n", getElement(rand() % (array->size)));

    free(array->array);
    free(array);

    return 0;
}