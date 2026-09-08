#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

// Singleton Pattern
static int *singleton_instance = NULL;

int* get_singleton_instance() {
    if (singleton_instance == NULL) {
        singleton_instance = (int *)malloc(sizeof(int));
        *singleton_instance = rand() % MAX_SIZE;
    }
    return singleton_instance;
}

// Factory Pattern
int* create_instance(int value) {
    int *instance = (int *)malloc(sizeof(int));
    *instance = value;
    return instance;
}

// Decorator Pattern
typedef void (*Operation)(int);

void increment_operation(int value) {
    printf("Incremented: %d\n", value + 1);
}

void decrement_operation(int value) {
    printf("Decremented: %d\n", value - 1);
}

void apply_operation(int *instance, Operation op) {
    (*op)(*instance);
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    int *singleton = get_singleton_instance();
    printf("Singleton Value: %d\n", *singleton);

    // Factory Pattern Usage
    int *instance = create_instance(rand() % MAX_SIZE);
    printf("Factory Value: %d\n", *instance);

    // Decorator Pattern Usage
    apply_operation(instance, increment_operation);
    apply_operation(instance, decrement_operation);

    free(singleton);
    free(instance);

    return 0;
}