#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*add)(int, int);
    int (*subtract)(int, int);
} Calculator;

Calculator* getCalculator() {
    static Calculator calc = {0, NULL, NULL};
    if (calc.add == NULL) {
        calc.add = (int (*)(int, int))malloc(sizeof(int (*)(int, int)));
        *calc.add = (int (*)(int, int))(int (*)(int, int))add;
        calc.subtract = (int (*)(int, int))malloc(sizeof(int (*)(int, int)));
        *calc.subtract = (int (*)(int, int))(int (*)(int, int))subtract;
    }
    return &calc;
}

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

int main() {
    srand(time(NULL));
    int a = rand() % 100;
    int b = rand() % 100;

    Calculator* calc = getCalculator();
    printf("a: %d, b: %d\n", a, b);
    printf("a + b = %d\n", calc->add(a, b));
    printf("a - b = %d\n", calc->subtract(a, b));

    free(calc->add);
    free(calc->subtract);

    return 0;
}