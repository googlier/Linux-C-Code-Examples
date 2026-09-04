#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instance->instance = instance;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    Singleton* singletonInstance = getInstance(randomValue);
    printf("Random value from Singleton instance: %d\n", singletonInstance->value);
    return 0;
}