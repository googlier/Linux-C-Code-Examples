#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

struct Singleton {
    int data;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* Singleton::getInstance(int data) {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = data;
    }
    return instance;
}

// Problem: Implement a function to calculate the factorial of a number using a singleton pattern to ensure only one instance exists

int factorial(int n) {
    if (n == 0) return 1;
    return n * factorial(n - 1);
}

int main() {
    srand(time(0));
    int data = rand() % 10;
    struct Singleton* singletonInstance = Singleton::getInstance(data);

    printf("Factorial of %d is %d\n", data, factorial(data));

    return 0;
}