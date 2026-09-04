#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Factory Method Design Pattern
typedef struct {
    void (*generate)();
} Generator;

void generateRandomNumbers() {
    int array[ARRAY_SIZE];
    srand(time(NULL));
    for(int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
        printf("%d ", array[i]);
    }
    printf("\n");
}

void generateFibonacci() {
    int array[ARRAY_SIZE];
    array[0] = 0;
    array[1] = 1;
    for(int i = 2; i < ARRAY_SIZE; i++) {
        array[i] = array[i-1] + array[i-2];
        printf("%d ", array[i]);
    }
    printf("\n");
}

Generator* createGenerator(int choice) {
    Generator* gen = (Generator*)malloc(sizeof(Generator));
    if(choice == 1) {
        gen->generate = generateRandomNumbers;
    } else {
        gen->generate = generateFibonacci;
    }
    return gen;
}

int main() {
    int choice;
    printf("Enter 1 for random numbers, 2 for Fibonacci sequence: ");
    scanf("%d", &choice);
    Generator* gen = createGenerator(choice);
    gen->generate();
    free(gen);
    return 0;
}