#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*) malloc(sizeof(Singleton));
        instance->instance = instance;
    }
    return instance;
}

int main() {
    srand(time(NULL));

    // Randomly select a design pattern
    int pattern = rand() % 3;
    Singleton *singleton;

    switch (pattern) {
        case 0:
            singleton = getInstance();
            singleton->data = rand() % 100;
            printf("Singleton Data: %d\n", singleton->data);
            break;
        case 1:
            printf("Observer Pattern: Not implemented\n");
            break;
        case 2:
            printf("Strategy Pattern: Not implemented\n");
            break;
        default:
            printf("Unknown Pattern\n");
            break;
    }

    return 0;
}