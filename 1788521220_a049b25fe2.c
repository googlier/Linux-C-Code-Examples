#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Pattern Implementation
typedef struct {
    int data;
    int *numbers;
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.count == 0) {
        instance.data = 0;
        instance.numbers = (int *)malloc(SIZE * sizeof(int));
        for (int i = 0; i < SIZE; i++) {
            instance.numbers[i] = rand() % 100;
        }
        instance.count = 1;
    }
    return &instance;
}

void displayNumbers() {
    Singleton *instance = getInstance();
    printf("Random Numbers: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", instance->numbers[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    displayNumbers();
    return 0;
}