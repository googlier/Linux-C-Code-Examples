#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Number;

Number createNumber(int value) {
    Number n;
    n.value = value;
    return n;
}

Number addNumbers(Number a, Number b) {
    Number result;
    result.value = a.value + b.value;
    return result;
}

int main() {
    srand(time(NULL));
    Number num1 = createNumber(rand() % 100);
    Number num2 = createNumber(rand() % 100);
    Number result = addNumbers(num1, num2);
    printf("Result: %d\n", result.value);
    return 0;
}