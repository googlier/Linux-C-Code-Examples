#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int *unique_ptr;
} Singleton;

Singleton *instance = NULL;

Singleton* getInstance(int value) {
    if (instance == NULL) {
        instance = (Singleton *)malloc(sizeof(Singleton));
        if (instance == NULL) {
            exit(1);
        }
        instance->value = value;
        instance->unique_ptr = (int *)malloc(sizeof(int));
        if (instance->unique_ptr == NULL) {
            exit(1);
        }
        *instance->unique_ptr = value;
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance->unique_ptr);
        free(instance);
        instance = NULL;
    }
}

// Problem: Generate a random number between 1 and 100 and store it in a Singleton instance

int main() {
    srand(time(0));
    int random_value = rand() % 100 + 1;

    Singleton *singleton_instance = getInstance(random_value);
    printf("Random Value: %d\n", singleton_instance->value);

    freeInstance();

    return 0;
}