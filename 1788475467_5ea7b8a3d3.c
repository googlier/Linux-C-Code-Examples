#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_NUMBERS 10

typedef struct {
    int numbers[MAX_NUMBERS];
    int count;
} NumberContainer;

NumberContainer* NumberContainer getInstance() {
    static NumberContainer instance;
    if (instance.count == 0) {
        srand(time(NULL));
        for (int i = 0; i < MAX_NUMBERS; i++) {
            instance.numbers[i] = rand() % 100;
            instance.count++;
        }
    }
    return &instance;
}

void printNumbers() {
    NumberContainer* container = getInstance();
    for (int i = 0; i < container->count; i++) {
        printf("%d ", container->numbers[i]);
    }
    printf("\n");
}

int main() {
    printNumbers();
    return 0;
}