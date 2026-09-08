#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton

#define MAX_NUMBERS 10

typedef struct {
    int numbers[MAX_NUMBERS];
    int count;
} NumberGenerator;

NumberGenerator* getInstance() {
    static NumberGenerator instance = { {0}, 0 };
    return &instance;
}

void addNumber(int num) {
    NumberGenerator *generator = getInstance();
    if (generator->count < MAX_NUMBERS) {
        generator->numbers[generator->count++] = num;
    }
}

void printNumbers() {
    NumberGenerator *generator = getInstance();
    for (int i = 0; i < generator->count; i++) {
        printf("%d ", generator->numbers[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));

    for (int i = 0; i < 15; i++) {
        addNumber(rand() % 100);
    }

    printNumbers();

    return 0;
}