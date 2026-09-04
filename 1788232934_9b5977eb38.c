#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instance->instance = instance;
    }
    return instance;
}

int main() {
    srand(time(0));
    int randomValue = rand() % 100;
    Singleton* singletonInstance = getInstance(randomValue);
    printf("Singleton value: %d\n", singletonInstance->value);
    return 0;
}