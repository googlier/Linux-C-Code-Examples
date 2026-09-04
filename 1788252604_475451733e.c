#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

void freeInstance(Singleton* instance) {
    free(instance);
}

int main() {
    srand(time(NULL));
    Singleton* singleton1 = getInstance();
    printf("Singleton Value: %d\n", singleton1->value);

    // Simulate multiple calls to getInstance
    Singleton* singleton2 = getInstance();
    printf("Singleton Value (second call): %d\n", singleton2->value);

    freeInstance(singleton1);
    freeInstance(singleton2);

    return 0;
}