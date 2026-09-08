#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data;
    int (*apply)(int);
} Decorator;

int apply_decorator(Decorator *decorator, int value) {
    return decorator->apply(decorator->data + value);
}

int multiply_by_two(int value) {
    return value * 2;
}

int main() {
    srand(time(0));

    int array[SIZE];
    for (int i = 0; i < SIZE; i++) {
        array[i] = rand() % 100;
    }

    Decorator decorator;
    decorator.data = 5;
    decorator.apply = multiply_by_two;

    for (int i = 0; i < SIZE; i++) {
        printf("%d -> %d\n", array[i], apply_decorator(&decorator, array[i]));
    }

    return 0;
}