#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = 0;
    }
    return instance;
}

void setData(int value) {
    getInstance()->data = value;
}

int getData() {
    return getInstance()->data;
}

// Problem: Implement a function that calculates the Fibonacci number at a given position using a singleton pattern
int fibonacci(int n) {
    if (n <= 1) {
        return n;
    }
    return getData() + setData(fibonacci(n - 1) + fibonacci(n - 2));
}

int main() {
    srand(time(NULL));
    int position = rand() % 20; // Random position between 0 and 19
    printf("Fibonacci at position %d is %d\n", position, fibonacci(position));
    return 0;
}