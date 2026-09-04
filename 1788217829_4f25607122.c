#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
    void (*operation)(int);
} Number;

void increment(int x) {
    x++;
}

void decrement(int x) {
    x--;
}

void doubleValue(int x) {
    x *= 2;
}

void halveValue(int x) {
    x /= 2;
}

void (*operationArray[])(int) = {increment, decrement, doubleValue, halveValue};

void executeRandomOperation(Number *num) {
    int index = rand() % 4;
    num->operation(num->value);
}

int main() {
    srand(time(0));
    Number num = {10, increment};
    printf("Original Value: %d\n", num.value);
    executeRandomOperation(&num);
    printf("Modified Value: %d\n", num.value);
    return 0;
}