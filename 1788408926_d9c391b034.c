#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100; // Random data initialization
    }
    return instance;
}

// Factory Design Pattern
typedef struct {
    Singleton* (*createInstance)();
} Factory;

Factory factory = {
    getInstance
};

// Strategy Design Pattern
typedef void (*Operation)(int);

void add(int a, int b) {
    printf("%d + %d = %d\n", a, b, a + b);
}

void subtract(int a, int b) {
    printf("%d - %d = %d\n", a, b, a - b);
}

void multiply(int a, int b) {
    printf("%d * %d = %d\n", a, b, a * b);
}

void divide(int a, int b) {
    if (b != 0) {
        printf("%d / %d = %d\n", a, b, a / b);
    } else {
        printf("Error: Division by zero\n");
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    Singleton* singleton = factory.createInstance();
    printf("Singleton data: %d\n", singleton->data);

    Operation operations[] = {add, subtract, multiply, divide};
    int choice = rand() % 4;

    operations[choice](10, 5);

    return 0;
}