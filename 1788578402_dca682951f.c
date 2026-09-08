#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(0)); // Seed for random number generation
    Singleton* instance1 = getInstance();
    Singleton* instance2 = getInstance();

    printf("Data in instance1: %d\n", instance1->data);
    printf("Data in instance2: %d\n", instance2->data);

    if (instance1 == instance2) {
        printf("Both instances point to the same memory address\n");
    } else {
        printf("Instances point to different memory addresses\n");
    }

    free(instance1);
    return 0;
}