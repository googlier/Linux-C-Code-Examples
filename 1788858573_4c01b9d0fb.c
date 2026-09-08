#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

// Factory Method Design Pattern
typedef struct {
    void (*generate)(int[], int);
} Generator;

void generateRandom(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

void generateSorted(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = i;
    }
}

Generator createGenerator(int type) {
    Generator g;
    if (type == 0) {
        g.generate = generateRandom;
    } else {
        g.generate = generateSorted;
    }
    return g;
}

int main() {
    srand(time(NULL));
    int arr[ARRAY_SIZE];
    int type = rand() % 2; // 0 for random, 1 for sorted

    Generator g = createGenerator(type);
    g.generate(arr, ARRAY_SIZE);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}