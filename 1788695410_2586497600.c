#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Number;

Number* createNumber(int value) {
    Number* num = (Number*)malloc(sizeof(Number));
    num->value = value;
    return num;
}

void destroyNumber(Number* num) {
    free(num);
}

void printNumber(Number* num) {
    printf("Number: %d\n", num->value);
}

int addNumbers(Number* num1, Number* num2) {
    return num1->value + num2->value;
}

int main() {
    srand(time(NULL));

    Number* num1 = createNumber(rand() % 100);
    Number* num2 = createNumber(rand() % 100);

    printf("Sum: %d\n", addNumbers(num1, num2));

    destroyNumber(num1);
    destroyNumber(num2);

    return 0;
}