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

// Factory Design Pattern
typedef void (*Operation)();

void add() {
    int a = rand() % 100;
    int b = rand() % 100;
    printf("Addition: %d + %d = %d\n", a, b, a + b);
}

void subtract() {
    int a = rand() % 100;
    int b = rand() % 100;
    printf("Subtraction: %d - %d = %d\n", a, b, a - b);
}

Operation createOperation(char *type) {
    if (strcmp(type, "add") == 0) {
        return add;
    } else if (strcmp(type, "subtract") == 0) {
        return subtract;
    } else {
        return NULL;
    }
}

int main() {
    srand(time(NULL));
    int numOperations = rand() % 5 + 1;
    Operation operations[numOperations];

    for (int i = 0; i < numOperations; i++) {
        char operationType[10];
        snprintf(operationType, sizeof(operationType), "add%d", i);
        operations[i] = createOperation(operationType);
    }

    for (int i = 0; i < numOperations; i++) {
        if (operations[i] != NULL) {
            operations[i]();
        }
    }

    printf("Singleton Instance: %d\n", getInstance());

    return 0;
}