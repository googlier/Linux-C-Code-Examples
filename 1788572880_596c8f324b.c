#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
    struct Singleton* (*getInstance)();
    void (*setData)(int);
    int (*getData)();
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = 0;
        instance->getInstance = getInstance;
        instance->setData = setData;
        instance->getData = getData;
    }
    return instance;
}

void setData(int value) {
    instance->data = value;
}

int getData() {
    return instance->data;
}

// Problem: Implement a function to calculate the factorial of a number using the Singleton pattern.

int factorial(int n) {
    if (n == 0)
        return 1;
    else
        return n * factorial(n - 1);
}

int main() {
    srand(time(NULL));

    struct Singleton* singleton = getInstance();
    int number = rand() % 10 + 1; // Random number between 1 and 10
    singleton->setData(number);

    printf("Factorial of %d is %d\n", number, factorial(singleton->getData()));

    return 0;
}