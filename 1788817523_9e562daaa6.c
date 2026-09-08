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

int main() {
    srand(time(NULL));
    int randomData = rand() % 100;
    Singleton *singletonInstance = getInstance(randomData);
    printf("Random Data: %d\n", singletonInstance->data);
    return 0;
}