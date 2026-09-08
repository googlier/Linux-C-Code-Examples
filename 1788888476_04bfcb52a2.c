#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Strategy design pattern
typedef void (*Operation)(int, int);

void add(int a, int b) {
    printf("Result: %d\n", a + b);
}

void subtract(int a, int b) {
    printf("Result: %d\n", a - b);
}

Operation chooseOperation(char op) {
    switch (op) {
        case '+': return add;
        case '-': return subtract;
        default: return NULL;
    }
}

int main() {
    srand(time(NULL));

    // Singleton pattern usage
    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    // Strategy pattern usage
    char op = (rand() % 2) ? '+' : '-';
    Operation operation = chooseOperation(op);
    if (operation != NULL) {
        operation(10, 5);
    } else {
        printf("Invalid operation\n");
    }

    return 0;
}