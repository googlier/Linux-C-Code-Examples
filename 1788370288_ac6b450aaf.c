#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern implementation in C
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100; // Random value between 0 and 99
    }
    return instance;
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    Singleton *singleton1 = getInstance();
    Singleton *singleton2 = getInstance();

    if (singleton1 == singleton2) {
        printf("Both instances are the same\n");
    } else {
        printf("Both instances are different\n");
    }

    printf("Singleton value: %d\n", singleton1->value);

    return 0;
}