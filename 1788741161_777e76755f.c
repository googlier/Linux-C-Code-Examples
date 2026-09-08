#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % 100;
    }
    return instance;
}

// Factory Method Design Pattern
typedef int (*FactoryMethod)();

FactoryMethod createFactoryMethod(int type) {
    switch (type) {
        case 0:
            return getInstance;
        default:
            return NULL;
    }
}

int main() {
    srand(time(NULL));

    // Create a factory method
    FactoryMethod factory = createFactoryMethod(rand() % 2);

    // Use the factory method to get an instance
    int* value = factory();

    // Print the value
    printf("Value: %d\n", *value);

    // Clean up
    free(value);

    return 0;
}