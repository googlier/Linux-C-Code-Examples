#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance = rand() % 100; // Random value for demonstration
    }
    return instance;
}

int main() {
    srand(time(0)); // Seed for random number generation

    Singleton* singleton1 = getInstance();
    Singleton* singleton2 = getInstance();

    if (singleton1 == singleton2) {
        printf("Same instance\n");
    } else {
        printf("Different instances\n");
    }

    printf("Singleton value: %d\n", singleton1->instance);

    free(singleton1);
    return 0;
}