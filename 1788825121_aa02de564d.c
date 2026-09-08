#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
static int* shared_data = NULL;
static int data_size = 0;

int* get_shared_data() {
    if (shared_data == NULL) {
        shared_data = (int*)malloc(ARRAY_SIZE * sizeof(int));
        if (shared_data == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(EXIT_FAILURE);
        }
        data_size = ARRAY_SIZE;
    }
    return shared_data;
}

void initialize_data() {
    srand(time(NULL));
    for (int i = 0; i < data_size; i++) {
        shared_data[i] = rand() % 100;
    }
}

void print_data() {
    for (int i = 0; i < data_size; i++) {
        printf("%d ", shared_data[i]);
    }
    printf("\n");
}

int main() {
    initialize_data();
    print_data();
    return 0;
}