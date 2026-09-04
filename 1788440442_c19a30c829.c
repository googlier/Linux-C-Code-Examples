#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
static int *singleton_instance = NULL;

int* get_singleton_instance() {
    if (singleton_instance == NULL) {
        singleton_instance = (int*)malloc(ARRAY_SIZE * sizeof(int));
        if (singleton_instance == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(1);
        }
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            singleton_instance[i] = rand() % 100;
        }
    }
    return singleton_instance;
}

void free_singleton_instance() {
    if (singleton_instance != NULL) {
        free(singleton_instance);
        singleton_instance = NULL;
    }
}

int main() {
    int *data = get_singleton_instance();

    printf("Array elements:\n");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");

    free_singleton_instance();

    return 0;
}