#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
static int *singleton_instance = NULL;

int* get_singleton_instance() {
    if (singleton_instance == NULL) {
        singleton_instance = (int*)malloc(sizeof(int) * ARRAY_SIZE);
        if (singleton_instance == NULL) {
            return NULL;
        }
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
    srand(time(NULL));

    int *singleton = get_singleton_instance();
    if (singleton == NULL) {
        printf("Failed to get singleton instance\n");
        return 1;
    }

    printf("Singleton instance values:\n");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", singleton[i]);
    }
    printf("\n");

    free_singleton_instance();

    return 0;
}