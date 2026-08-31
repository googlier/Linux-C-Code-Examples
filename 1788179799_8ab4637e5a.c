#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
static int* shared_data = NULL;

int* get_shared_data() {
    if (shared_data == NULL) {
        shared_data = (int*)malloc(SIZE * sizeof(int));
        if (shared_data == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(1);
        }
    }
    return shared_data;
}

// Factory Design Pattern
typedef struct {
    void (*generate_data)(int*);
} DataGenerator;

void generate_random_data(int* data) {
    srand(time(0));
    for (int i = 0; i < SIZE; i++) {
        data[i] = rand() % 100;
    }
}

DataGenerator* create_data_generator() {
    DataGenerator* generator = (DataGenerator*)malloc(sizeof(DataGenerator));
    if (generator == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    generator->generate_data = generate_random_data;
    return generator;
}

int main() {
    DataGenerator* generator = create_data_generator();
    int* data = get_shared_data();
    generator->generate_data(data);
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");
    free(generator);
    free(data);
    return 0;
}