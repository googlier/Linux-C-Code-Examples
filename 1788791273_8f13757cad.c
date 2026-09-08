#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Strategy

typedef struct {
    int data;
    void (*process)(int);
} Number;

void square(int num) {
    printf("Square: %d\n", num * num);
}

void cube(int num) {
    printf("Cube: %d\n", num * num * num);
}

void processNumber(Number *num) {
    num->process(num->data);
}

int main() {
    srand(time(NULL));
    int randomNum = rand() % 100;

    Number number;
    number.data = randomNum;

    int choice = rand() % 2;
    if (choice == 0) {
        number.process = square;
    } else {
        number.process = cube;
    }

    processNumber(&number);

    return 0;
}