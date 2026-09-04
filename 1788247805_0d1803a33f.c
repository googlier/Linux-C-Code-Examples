#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Design Pattern: Singleton
static int* shared_data = NULL;

int* get_shared_data() {
    if (shared_data == NULL) {
        shared_data = (int*)malloc(SIZE * sizeof(int));
        if (shared_data == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(1);
        }
        for (int i = 0; i < SIZE; i++) {
            shared_data[i] = rand() % 100;
        }
    }
    return shared_data;
}

void free_shared_data() {
    if (shared_data != NULL) {
        free(shared_data);
        shared_data = NULL;
    }
}

// Problem: Implement a function to calculate the average of the numbers in the shared data
float calculate_average() {
    int* data = get_shared_data();
    int sum = 0;
    for (int i = 0; i < SIZE; i++) {
        sum += data[i];
    }
    return (float)sum / SIZE;
}

int main() {
    srand(time(NULL));
    float average = calculate_average();
    printf("Average: %.2f\n", average);
    free_shared_data();
    return 0;
}