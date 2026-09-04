#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
#define INSTANCE_OF(type, instance) ((type*)instance)

typedef struct {
    void (*log)(const char*);
} Logger;

Logger* Logger_getInstance() {
    static Logger instance = {0};
    if (instance.log == NULL) {
        instance.log = printf;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int, int);
} MathOperation;

void add(int a, int b) {
    printf("Result: %d\n", a + b);
}

void subtract(int a, int b) {
    printf("Result: %d\n", a - b);
}

MathOperation* MathOperation_getInstance(char* operation) {
    static MathOperation instance = {0};
    if (instance.execute == NULL) {
        if (strcmp(operation, "add") == 0) {
            instance.execute = add;
        } else if (strcmp(operation, "subtract") == 0) {
            instance.execute = subtract;
        }
    }
    return &instance;
}

int main() {
    Logger* logger = Logger_getInstance();
    MathOperation* operation = MathOperation_getInstance("add");
    operation->execute(5, 3);
    return 0;
}