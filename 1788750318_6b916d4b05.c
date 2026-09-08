#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
static int* sharedResource = NULL;
static int initialized = 0;

int* getSharedResource() {
    if (!initialized) {
        sharedResource = (int*)malloc(sizeof(int) * ARRAY_SIZE);
        for (int i = 0; i < ARRAY_SIZE; i++) {
            sharedResource[i] = rand() % 100;
        }
        initialized = 1;
    }
    return sharedResource;
}

// Factory Method Design Pattern
typedef struct {
    int (*create)();
} FactoryMethod;

int createResource() {
    return rand() % 100;
}

FactoryMethod resourceFactory = {createResource};

// Strategy Design Pattern
typedef struct {
    int (*algorithm)(int*);
} Strategy;

int sumAlgorithm(int* array) {
    int sum = 0;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        sum += array[i];
    }
    return sum;
}

int maxAlgorithm(int* array) {
    int max = array[0];
    for (int i = 1; i < ARRAY_SIZE; i++) {
        if (array[i] > max) {
            max = array[i];
        }
    }
    return max;
}

Strategy strategies[2] = { {sumAlgorithm}, {maxAlgorithm} };

int main() {
    srand(time(NULL));

    int* shared = getSharedResource();
    printf("Shared Resource: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", shared[i]);
    }
    printf("\n");

    int choice = rand() % 2;
    int result = strategies[choice].algorithm(shared);
    printf("Result of %s: %d\n", (choice == 0) ? "Sum" : "Max", result);

    free(sharedResource);
    return 0;
}