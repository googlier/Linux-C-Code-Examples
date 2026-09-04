#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

// Singleton Class
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

// Function to get the instance of Singleton
Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*) malloc(sizeof(Singleton));
        instance->value = rand() % 100; // Random value between 0 and 99
        instance->instance = instance;
    }
    return instance;
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    Singleton *singleton1 = getInstance();
    Singleton *singleton2 = getInstance();

    printf("Singleton Value: %d\n", singleton1->value);
    printf("Is singleton1 and singleton2 the same instance? %s\n", singleton1 == singleton2 ? "Yes" : "No");

    return 0;
}