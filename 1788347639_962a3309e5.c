#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(0)); // Seed for random number generation

    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    Singleton* anotherSingleton = getInstance();
    printf("Another singleton data: %d\n", anotherSingleton->data);

    if (singleton == anotherSingleton) {
        printf("Both instances are the same.\n");
    } else {
        printf("Instances are different.\n");
    }

    return 0;
}