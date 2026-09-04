#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton design pattern
static int* shared_resource = NULL;

int* get_shared_resource() {
    if (shared_resource == NULL) {
        shared_resource = (int*)malloc(sizeof(int) * ARRAY_SIZE);
        if (shared_resource == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(EXIT_FAILURE);
        }
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            shared_resource[i] = rand() % 100;
        }
    }
    return shared_resource;
}

void free_shared_resource() {
    if (shared_resource != NULL) {
        free(shared_resource);
        shared_resource = NULL;
    }
}

int main() {
    int* resource = get_shared_resource();
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", resource[i]);
    }
    printf("\n");
    free_shared_resource();
    return 0;
}