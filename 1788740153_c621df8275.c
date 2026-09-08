#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int *data;
    int size;
    int capacity;
    int (*getRandomElement)();
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = 0;
        instance->data = NULL;
        instance->size = 0;
        instance->capacity = 0;
        instance->getRandomElement = NULL;
    }
    return instance;
}

void initializeSingleton(int size) {
    Singleton *instance = getInstance();
    instance->data = (int*)malloc(size * sizeof(int));
    instance->capacity = size;
    for (int i = 0; i < size; i++) {
        instance->data[i] = i;
    }
    instance->size = size;
}

int getRandomElement() {
    Singleton *instance = getInstance();
    if (instance->size == 0) return -1;
    return instance->data[rand() % instance->size];
}

int main() {
    srand(time(0));
    initializeSingleton(10);
    Singleton *instance = getInstance();
    instance->getRandomElement = getRandomElement;
    printf("Random Element: %d\n", instance->getRandomElement());
    free(instance->data);
    free(instance);
    return 0;
}