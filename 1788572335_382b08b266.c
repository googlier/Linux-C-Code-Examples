#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Factory pattern for creating different types of operations
typedef struct Operation {
    char *name;
    int (*execute)(int, int);
} Operation;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

int multiply(int a, int b) {
    return a * b;
}

int divide(int a, int b) {
    if (b != 0) return a / b;
    return 0; // Handle division by zero
}

Operation operations[] = {
    {"Add", add},
    {"Subtract", subtract},
    {"Multiply", multiply},
    {"Divide", divide}
};

Operation* get_operation(const char* name) {
    for (int i = 0; i < sizeof(operations) / sizeof(operations[0]); i++) {
        if (strcmp(operations[i].name, name) == 0) {
            return &operations[i];
        }
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    int a = rand() % MAX_NUM;
    int b = rand() % MAX_NUM;
    const char* operation_name = operations[rand() % (sizeof(operations) / sizeof(operations[0]))].name;

    Operation* operation = get_operation(operation_name);
    if (operation != NULL) {
        printf("Result of %s %d and %d is %d\n", operation_name, a, b, operation->execute(a, b));
    } else {
        printf("Invalid operation\n");
    }

    return 0;
}