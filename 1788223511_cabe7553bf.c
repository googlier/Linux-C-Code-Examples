#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    static int created = 0;

    if (created < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        created++;
    }

    return instance;
}

// Strategy Design Pattern
typedef void (*Operation)(int, int);

void add(int a, int b) {
    printf("Result: %d\n", a + b);
}

void subtract(int a, int b) {
    printf("Result: %d\n", a - b);
}

Operation getOperation(char op) {
    switch(op) {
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

    // Singleton Usage
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Strategy Usage
    char operation = rand() % 2 == 0 ? '+' : '-';
    Operation opFunc = getOperation(operation);
    if (opFunc != NULL) {
        opFunc(10, 5);
    } else {
        printf("Invalid Operation\n");
    }

    return 0;
}