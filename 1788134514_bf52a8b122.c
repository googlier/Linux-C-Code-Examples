```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_VALUE 100

// Singleton instance
static int *singletonInstance = NULL;

// Singleton GetInstance method
int* getInstance() {
    if (singletonInstance == NULL) {
        singletonInstance = (int*)malloc(sizeof(int));
        if (singletonInstance == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(EXIT_FAILURE);
        }
        *singletonInstance = rand() % MAX_VALUE;
    }
    return singletonInstance;
}

// Factory Pattern
typedef struct {
    int (*create)();
} Factory;

Factory* createFactory() {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    if (factory == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    factory->create = getInstance;
    return factory;
}

int main() {
    srand(time(NULL));

    // Create a factory
    Factory* factory = createFactory();

    // Get the singleton instance using the factory
    int* instance = factory->create();

    // Print the value of the singleton instance
    printf("Singleton Value: %d\n", *instance);

    // Clean up
    free(factory);
    free(instance);

    return 0;
}
```