#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

#define MAX_NUMBERS 10

typedef struct {
    int numbers[MAX_NUMBERS];
    int count;
} NumberHolder;

NumberHolder* getInstance() {
    static NumberHolder instance;
    return &instance;
}

void addNumber(int number) {
    NumberHolder* holder = getInstance();
    if (holder->count < MAX_NUMBERS) {
        holder->numbers[holder->count++] = number;
    }
}

void printNumbers() {
    NumberHolder* holder = getInstance();
    for (int i = 0; i < holder->count; i++) {
        printf("%d ", holder->numbers[i]);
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