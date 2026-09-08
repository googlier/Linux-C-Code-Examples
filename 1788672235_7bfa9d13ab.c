#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern implementation
#define MAX_NUMBERS 10

typedef struct {
    int *numbers;
    int count;
} Singleton;

Singleton* SingletonGetInstance() {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        instance.count = 0;
        instance.numbers = (int*)malloc(MAX_NUMBERS * sizeof(int));
        if (!instance.numbers) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(EXIT_FAILURE);
        }
        initialized = 1;
    }

    return &instance;
}

void SingletonAddNumber(int number) {
    Singleton *instance = SingletonGetInstance();
    if (instance->count < MAX_NUMBERS) {
        instance->numbers[instance->count++] = number;
    } else {
        fprintf(stderr, "Maximum numbers reached\n");
    }
}

void SingletonPrintNumbers() {
    Singleton *instance = SingletonGetInstance();
    printf("Numbers in the Singleton instance: ");
    for (int i = 0; i < instance->count; i++) {
        printf("%d ", instance->numbers[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 15; i++) {
        SingletonAddNumber(rand() % 100);
    }

    SingletonPrintNumbers();

    return 0;
}