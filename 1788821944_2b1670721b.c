#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int data;
    int *array;
    int size;
} Singleton;

static Singleton* instance = NULL;

Singleton* getInstance() {
    if (instance == NULL && instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->size = 10;
        instance->array = (int*)malloc(instance->size * sizeof(int));
        srand(time(NULL));
        for (int i = 0; i < instance->size; i++) {
            instance->array[i] = rand() % 100;
        }
    }
    return instance;
}

void printData() {
    Singleton* s = getInstance();
    printf("Data: %d\n", s->data);
    printf("Array: ");
    for (int i = 0; i < s->size; i++) {
        printf("%d ", s->array[i]);
    }
    printf("\n");
}

int main() {
    printData();
    return 0;
}