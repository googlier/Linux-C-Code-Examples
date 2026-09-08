#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Singleton Design Pattern
typedef struct {
    int *numbers;
    int count;
} NumberHolder;

NumberHolder* getNumberHolder() {
    static NumberHolder *holder = NULL;
    if (holder == NULL) {
        holder = (NumberHolder*)malloc(sizeof(NumberHolder));
        holder->numbers = (int*)malloc(MAX_NUM * sizeof(int));
        holder->count = 0;
        srand(time(NULL));
    }
    return holder;
}

void addNumber(int number) {
    NumberHolder *holder = getNumberHolder();
    if (holder->count < MAX_NUM) {
        holder->numbers[holder->count++] = number;
    }
}

void printNumbers() {
    NumberHolder *holder = getNumberHolder();
    for (int i = 0; i < holder->count; i++) {
        printf("%d ", holder->numbers[i]);
    }
    printf("\n");
}

int main() {
    addNumber(10);
    addNumber(20);
    addNumber(30);
    printNumbers();
    return 0;
}