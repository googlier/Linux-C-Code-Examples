#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
static int* singleton_instance = NULL;

int* get_instance() {
    if (singleton_instance == NULL) {
        singleton_instance = (int*)malloc(ARRAY_SIZE * sizeof(int));
        srand(time(0));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            singleton_instance[i] = rand() % 100;
        }
    }
    return singleton_instance;
}

void free_instance() {
    if (singleton_instance != NULL) {
        free(singleton_instance);
        singleton_instance = NULL;
    }
}

int main() {
    int* instance = get_instance();
    printf("Random numbers: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", instance[i]);
    }
    printf("\n");

    free_instance();

    return 0;
}