#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int instance_count;
} Singleton;

Singleton* get_instance() {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        instance.instance_count = 0;
        initialized = 1;
    }

    if (instance.instance_count >= MAX_INSTANCES) {
        printf("Cannot create more instances\n");
        exit(1);
    }

    instance.instance_count++;
    return &instance;
}

// Problem: Generate a list of random numbers and find the second largest
void generate_and_find_second_largest(int size, int *array) {
    srand(time(NULL));

    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }

    int largest = array[0];
    int second_largest = array[0];

    for (int i = 1; i < size; i++) {
        if (array[i] > largest) {
            second_largest = largest;
            largest = array[i];
        } else if (array[i] > second_largest && array[i] != largest) {
            second_largest = array[i];
        }
    }

    printf("Second largest number: %d\n", second_largest);
}

int main() {
    int size = 10;
    int *array = (int *)malloc(size * sizeof(int));

    generate_and_find_second_largest(size, array);

    free(array);

    return 0;
}