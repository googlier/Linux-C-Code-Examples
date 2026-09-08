#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
static int instance = 0;
static int *singleton_instance = NULL;

int *get_singleton_instance() {
    if (!instance) {
        singleton_instance = (int *)malloc(sizeof(int));
        *singleton_instance = 42;
        instance = 1;
    }
    return singleton_instance;
}

void free_singleton_instance() {
    if (singleton_instance) {
        free(singleton_instance);
        instance = 0;
    }
}

int main() {
    srand(time(NULL));
    int *instance1 = get_singleton_instance();
    printf("Singleton Instance Value: %d\n", *instance1);

    // Random number generation and manipulation
    int random_number = rand() % 100;
    printf("Random Number: %d\n", random_number);

    if (random_number > 50) {
        *instance1 = random_number;
        printf("Updated Singleton Instance Value: %d\n", *instance1);
    }

    free_singleton_instance();
    return 0;
}