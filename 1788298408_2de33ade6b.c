#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Factory design pattern
typedef struct {
    void (*generate)(int*);
} Generator;

void generateRandom(int* arr) {
    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }
}

void generateEven(int* arr) {
    for (int i = 0; i < SIZE; i++) {
        arr[i] = 2 * (rand() % 50);
    }
}

Generator randomGenerator = {generateRandom};
Generator evenGenerator = {generateEven};

int main() {
    srand(time(NULL));
    int arr[SIZE];
    Generator* generator = &randomGenerator;

    generator->generate(arr);

    printf("Generated array: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}