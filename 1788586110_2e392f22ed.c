#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
static int *instance = NULL;
static int *create_instance() {
    int *data = (int *)malloc(ARRAY_SIZE * sizeof(int));
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        data[i] = rand() % 100;
    }
    return data;
}

int *get_instance() {
    if (instance == NULL) {
        instance = create_instance();
    }
    return instance;
}

void free_instance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

int main() {
    int *data = get_instance();
    printf("Random Numbers: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");

    free_instance();

    return 0;
}