#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton

// Singleton class
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

// Create a new instance of Singleton
Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance != NULL) {
            instance->value = rand() % 100;
        }
    }
    return instance;
}

// Main function
int main() {
    srand(time(NULL));
    Singleton* instance = getInstance();
    printf("Singleton value: %d\n", instance->value);
    return 0;
}