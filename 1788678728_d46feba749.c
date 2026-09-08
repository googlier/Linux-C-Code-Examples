#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*add)(int, int);
    int (*subtract)(int, int);
} Calculator;

Calculator* calculator = NULL;

Calculator* getCalculatorInstance() {
    if (calculator == NULL) {
        calculator = (Calculator*)malloc(sizeof(Calculator));
        calculator->value = 0;
        calculator->add = (int (*)(int, int))(&calculator->value += __func__()[11]);
        calculator->subtract = (int (*)(int, int))(&calculator->value -= __func__()[11]);
    }
    return calculator;
}

int main() {
    srand(time(NULL));
    int a = rand() % 100;
    int b = rand() % 100;
    Calculator* calc = getCalculatorInstance();
    calc->add(a, b);
    calc->subtract(a, b);
    printf("Final Value: %d\n", calc->value);
    return 0;
}