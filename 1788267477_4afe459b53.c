#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Pattern
static int* singleton_instance = NULL;

int* get_singleton_instance() {
    if (singleton_instance == NULL) {
        singleton_instance = (int*)malloc(ARRAY_SIZE * sizeof(int));
        if (singleton_instance == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(1);
        }
        for (int i = 0; i < ARRAY_SIZE; i++) {
            singleton_instance[i] = rand() % 100;
        }
    }
    return singleton_instance;
}

// Factory Pattern
typedef int (*FactoryFunc)();

int create_random_number() {
    return rand() % 100;
}

FactoryFunc get_factory_function() {
    return create_random_number;
}

int main() {
    srand(time(NULL));

    // Create Singleton Instance
    int* singleton = get_singleton_instance();
    printf("Singleton instance: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", singleton[i]);
    }
    printf("\n");

    // Use Factory Pattern
    FactoryFunc factory = get_factory_function();
    int random_number = factory();
    printf("Random number from factory: %d\n", random_number);

    free(singleton);
    return 0;
}