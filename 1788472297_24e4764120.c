#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int instance;
} Singleton;

Singleton* SingletonGetInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance = 42; // Example value
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int random_number = rand() % 100;

    Singleton* singleton = SingletonGetInstance();
    printf("Random Number: %d\n", random_number);
    printf("Singleton Instance Value: %d\n", singleton->instance);

    return 0;
}