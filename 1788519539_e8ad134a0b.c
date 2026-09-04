#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = 42; // Random initial value
    }
    return instance;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    // Adding a random value between 1 and 100 to the singleton's value
    singleton->value += rand() % 100 + 1;
    printf("Updated Singleton value: %d\n", singleton->value);

    free(singleton);
    return 0;
}