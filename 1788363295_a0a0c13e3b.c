#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static int* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % 100;
    }
    return instance;
}

// Factory Pattern
typedef int (*Creator)(int, int);

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

Creator createFunction(char op) {
    if (op == '+') {
        return add;
    } else if (op == '-') {
        return subtract;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    int* singletonValue = getInstance();
    printf("Singleton Value: %d\n", *singletonValue);

    // Factory Pattern Usage
    char operation = rand() % 2 == 0 ? '+' : '-';
    Creator func = createFunction(operation);
    int a = rand() % 50;
    int b = rand() % 50;
    int result = func(a, b);
    printf("Operation: %c\n", operation);
    printf("Result: %d\n", result);

    return 0;
}