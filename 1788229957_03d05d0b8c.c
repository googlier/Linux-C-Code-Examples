#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Design Pattern: Singleton
static int* shared_resource = NULL;

int* get_shared_resource() {
    if (shared_resource == NULL) {
        shared_resource = (int*)malloc(SIZE * sizeof(int));
        if (shared_resource == NULL) {
            exit(1);
        }
        for (int i = 0; i < SIZE; i++) {
            shared_resource[i] = rand() % 100;
        }
    }
    return shared_resource;
}

void free_shared_resource() {
    free(shared_resource);
    shared_resource = NULL;
}

void print_shared_resource() {
    int* resource = get_shared_resource();
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", resource[i]);
    }
    printf("\n");
    free_shared_resource();
}

int main() {
    srand(time(NULL));
    print_shared_resource();
    return 0;
}