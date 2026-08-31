#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_NUMBERS 10

static int *numbers = NULL;
static int count = 0;

int* getNumbers() {
    if (numbers == NULL) {
        numbers = (int*)malloc(MAX_NUMBERS * sizeof(int));
        srand(time(NULL));
        for (int i = 0; i < MAX_NUMBERS; i++) {
            numbers[i] = rand() % 100;
        }
    }
    return numbers;
}

void freeNumbers() {
    if (numbers != NULL) {
        free(numbers);
        numbers = NULL;
    }
}

// Problem: Generate a list of 10 random numbers between 0 and 99 and print them

int main() {
    int *randomNumbers = getNumbers();
    printf("Random Numbers:\n");
    for (int i = 0; i < MAX_NUMBERS; i++) {
        printf("%d ", randomNumbers[i]);
    }
    printf("\n");
    freeNumbers();
    return 0;
}