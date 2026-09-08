#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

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

void displayValue(Singleton* singleton) {
    printf("Singleton Value: %d\n", singleton->value);
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % ARRAY_SIZE;

    Singleton* singletonInstance = getInstance(randomValue);
    displayValue(singletonInstance);

    return 0;
}