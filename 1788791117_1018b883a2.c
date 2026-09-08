#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1
typedef struct Singleton {
    int data;
    struct Singleton* instances[MAX_INSTANCES];
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(Singleton));
        instance->data = data;
        for (int i = 0; i < MAX_INSTANCES; i++) {
            instance->instances[i] = NULL;
        }
    }
    return instance;
}

// Strategy Pattern
typedef void (*Strategy)(int, int);

void add(int a, int b) {
    printf("Addition: %d\n", a + b);
}

void subtract(int a, int b) {
    printf("Subtraction: %d\n", a - b);
}

Strategy getStrategy(char operation) {
    switch (operation) {
        case '+':
            return add;
        case '-':
            return subtract;
        default:
            return NULL;
    }
}

int main() {
    srand(time(0));
    int choice = rand() % 2;

    Singleton* singleton = getInstance(choice);
    if (choice == 0) {
        singleton->data = 10;
    } else {
        singleton->data = 20;
    }

    Strategy strategy = getStrategy('+');
    if (strategy) {
        strategy(singleton->data, 5);
    } else {
        printf("Invalid operation\n");
    }

    return 0;
}