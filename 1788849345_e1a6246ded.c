#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

#define MAX_NUM 100

typedef struct {
    int number;
    int* numbers;
} RandomNumberGenerator;

RandomNumberGenerator* getInstance() {
    static RandomNumberGenerator instance;
    static int initialized = 0;
    if (!initialized) {
        instance.number = rand() % MAX_NUM;
        instance.numbers = (int*)malloc(MAX_NUM * sizeof(int));
        for (int i = 0; i < MAX_NUM; i++) {
            instance.numbers[i] = rand() % MAX_NUM;
        }
        initialized = 1;
    }
    return &instance;
}

void printNumber() {
    RandomNumberGenerator* generator = getInstance();
    printf("Random Number: %d\n", generator->number);
}

void printNumbers() {
    RandomNumberGenerator* generator = getInstance();
    printf("Random Numbers: ");
    for (int i = 0; i < MAX_NUM; i++) {
        printf("%d ", generator->numbers[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    printNumber();
    printNumbers();
    return 0;
}