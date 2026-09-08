#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_NUMBERS 10

typedef struct {
    int *numbers;
    int count;
} NumberManager;

NumberManager *getNumberManager() {
    static NumberManager instance = {NULL, 0};
    if (!instance.count) {
        instance.count = MAX_NUMBERS;
        instance.numbers = (int *)malloc(instance.count * sizeof(int));
        srand(time(NULL));
        for (int i = 0; i < instance.count; i++) {
            instance.numbers[i] = rand() % 100;
        }
    }
    return &instance;
}

int getNumber(int index) {
    NumberManager *manager = getNumberManager();
    if (index >= 0 && index < manager->count) {
        return manager->numbers[index];
    }
    return -1; // Invalid index
}

int main() {
    int number = getNumber(5);
    printf("Random Number: %d\n", number);
    return 0;
}