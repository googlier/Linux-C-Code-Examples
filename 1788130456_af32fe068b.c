```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory design pattern
typedef struct {
    int (*operation)(int, int);
} Operator;

Operator add = { .operation = (int (*)(int, int)) (+) };
Operator subtract = { .operation = (int (*)(int, int)) (-) };
Operator multiply = { .operation = (int (*)(int, int)) (*) };
Operator divide = { .operation = (int (*)(int, int)) (/) };

Operator* getOperator(char op) {
    switch (op) {
        case '+': return &add;
        case '-': return &subtract;
        case '*': return &multiply;
        case '/': return &divide;
        default: return NULL;
    }
}

int main() {
    srand(time(NULL));
    int num1 = rand() % 100;
    int num2 = rand() % 100;
    char op = rand() % 4 + '+';
    Operator* operator = getOperator(op);

    if (operator) {
        printf("%d %c %d = %d\n", num1, op, num2, operator->operation(num1, num2));
    } else {
        printf("Invalid operator\n");
    }

    return 0;
}
```