#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Design Pattern: Singleton
// Ensure a class has only one instance and provide a global point of access to it

typedef struct {
    int data;
} Singleton;

Singleton* getSingletonInstance() {
    static Singleton instance;
    static int firstTime = 1;
    if (firstTime) {
        instance.data = rand() % 100;
        firstTime = 0;
    }
    return &instance;
}

int main() {
    srand(time(NULL));

    Singleton* instance = getSingletonInstance();
    printf("Singleton data: %d\n", instance->data);

    Singleton* anotherInstance = getSingletonInstance();
    printf("Another instance data: %d\n", anotherInstance->data);

    if (instance == anotherInstance) {
        printf("Both instances are the same\n");
    } else {
        printf("Instances are different\n");
    }

    return 0;
}