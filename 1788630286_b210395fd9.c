#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Design Pattern: Singleton
static int* shared_resource = NULL;

int* get_shared_resource() {
    if (shared_resource == NULL) {
        shared_resource = (int*)malloc(sizeof(int) * ARRAY_SIZE);
        if (shared_resource == NULL) {
            return NULL;
        }
        for (int i = 0; i < ARRAY_SIZE; i++) {
            shared_resource[i] = rand() % 100;
        }
    }
    return shared_resource;
}

// Function to calculate the sum of an array
int calculate_sum(int* array, int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += array[i];
    }
    return sum;
}

int main() {
    srand(time(NULL));
    int* resource = get_shared_resource();
    if (resource != NULL) {
        int sum = calculate_sum(resource, ARRAY_SIZE);
        printf("Sum of array elements: %d\n", sum);
        free(resource);
    } else {
        printf("Failed to allocate memory for shared resource\n");
    }
    return 0;
}