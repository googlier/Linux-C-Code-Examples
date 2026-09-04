#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Factory Method pattern
typedef struct {
    void (*generate)(int arr[], int size);
} ArrayGenerator;

void generateRandomArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

void generateSortedArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = i;
    }
}

ArrayGenerator* createArrayGenerator(int type) {
    static ArrayGenerator generators[2] = {
        {generateRandomArray},
        {generateSortedArray}
    };
    return &generators[type];
}

int main() {
    srand(time(0));
    int array[ARRAY_SIZE];
    ArrayGenerator* generator = createArrayGenerator(rand() % 2);

    generator->generate(array, ARRAY_SIZE);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    return 0;
}