#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
static int* singleton_data = NULL;

int* get_singleton_data() {
    if (singleton_data == NULL) {
        singleton_data = (int*)malloc(ARRAY_SIZE * sizeof(int));
        if (singleton_data == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(1);
        }
        for (int i = 0; i < ARRAY_SIZE; i++) {
            singleton_data[i] = rand() % 100;
        }
    }
    return singleton_data;
}

void free_singleton_data() {
    if (singleton_data != NULL) {
        free(singleton_data);
        singleton_data = NULL;
    }
}

int main() {
    srand(time(NULL));

    int* data = get_singleton_data();

    printf("Random Data: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");

    free_singleton_data();

    return 0;
}