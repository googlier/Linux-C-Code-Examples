#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

void setData(Singleton *singleton, int data) {
    singleton->data = data;
}

int getData(Singleton *singleton) {
    return singleton->data;
}

int main() {
    srand(time(NULL));
    int randomData = rand() % 100;
    Singleton *singleton = getInstance(randomData);
    printf("Initial data: %d\n", getData(singleton));
    setData(singleton, rand() % 100);
    printf("Updated data: %d\n", getData(singleton));
    free(singleton);
    return 0;
}