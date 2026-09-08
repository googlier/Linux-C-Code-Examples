#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int instance = 0;

int getInstance() {
    if (instance == 0) {
        instance = 1;
    }
    return instance;
}

// Factory Method Design Pattern
typedef void (*Operation)(int, int);

void add(int a, int b) {
    printf("Add: %d + %d = %d\n", a, b, a + b);
}

void subtract(int a, int b) {
    printf("Subtract: %d - %d = %d\n", a, b, a - b);
}

Operation createOperation(char op) {
    switch (op) {
        case '+':
            return add;
        case '-':
            return subtract;
        default:
            return NULL;
    }
}

int main() {
    srand(time(NULL));
    int num1 = rand() % 100;
    int num2 = rand() % 100;
    char op = rand() % 2 ? '+' : '-';

    printf("Numbers: %d and %d\n", num1, num2);
    printf("Operation: %c\n", op);

    Operation operation = createOperation(op);
    if (operation != NULL) {
        operation(num1, num2);
    } else {
        printf("Invalid operation\n");
    }

    int instanceNum = getInstance();
    printf("Instance number: %d\n", instanceNum);

    return 0;
}