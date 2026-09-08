#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
static int* shared_data = NULL;
static int shared_data_init = 0;

int* get_shared_data() {
    if (!shared_data_init) {
        shared_data = (int*)malloc(ARRAY_SIZE * sizeof(int));
        if (shared_data == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(EXIT_FAILURE);
        }
        for (int i = 0; i < ARRAY_SIZE; i++) {
            shared_data[i] = rand() % 100;
        }
        shared_data_init = 1;
    }
    return shared_data;
}

// Factory Design Pattern
typedef int (*ArrayOperation)(int*);

int operation_sum(int* data) {
    int sum = 0;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        sum += data[i];
    }
    return sum;
}

int operation_average(int* data) {
    return operation_sum(data) / ARRAY_SIZE;
}

ArrayOperation get_array_operation(const char* operation_type) {
    if (strcmp(operation_type, "sum") == 0) {
        return operation_sum;
    } else if (strcmp(operation_type, "average") == 0) {
        return operation_average;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    ArrayOperation operation = get_array_operation("average");
    int* data = get_shared_data();
    int result = operation(data);
    printf("Result: %d\n", result);
    return 0;
}