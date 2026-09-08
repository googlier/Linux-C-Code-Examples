#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

void setData(int data) {
    getInstance()->data = data;
}

int getData() {
    return getInstance()->data;
}

void destroyInstance() {
    Singleton* instance = getInstance();
    instance->data = 0;
    free(instance);
    instance->instance = NULL;
}

int main() {
    srand(time(NULL));
    printf("Random number: %d\n", getData());
    setData(42);
    printf("Updated number: %d\n", getData());
    destroyInstance();
    return 0;
}