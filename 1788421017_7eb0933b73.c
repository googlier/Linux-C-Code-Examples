#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int number;
} NumberWrapper;

NumberWrapper* createNumber(int num) {
    NumberWrapper* nw = (NumberWrapper*)malloc(sizeof(NumberWrapper));
    nw->number = num;
    return nw;
}

void freeNumber(NumberWrapper* nw) {
    free(nw);
}

void* applyFunction(void* (*func)(void*), void* arg) {
    return func(arg);
}

void* incrementNumber(void* arg) {
    NumberWrapper* nw = (NumberWrapper*)arg;
    nw->number += 1;
    return arg;
}

int main() {
    srand(time(NULL));
    int randomNum = rand() % 100;
    NumberWrapper* nw = createNumber(randomNum);

    printf("Original Number: %d\n", nw->number);

    applyFunction(incrementNumber, nw);

    printf("Incremented Number: %d\n", nw->number);

    freeNumber(nw);

    return 0;
}