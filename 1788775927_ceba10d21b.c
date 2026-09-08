#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton *instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if(instance == NULL) {
        instance = (struct Singleton*) malloc(sizeof(struct Singleton));
        instance->data = rand();
    }
    return instance;
}

// Strategy Design Pattern
typedef void (*Strategy)(int, int);

void add(int a, int b) {
    printf("Result: %d\n", a + b);
}

void subtract(int a, int b) {
    printf("Result: %d\n", a - b);
}

void multiply(int a, int b) {
    printf("Result: %d\n", a * b);
}

void divide(int a, int b) {
    if(b != 0) {
        printf("Result: %f\n", (float)a / b);
    } else {
        printf("Error: Division by zero\n");
    }
}

int main() {
    srand(time(0));
    struct Singleton *s = getInstance();
    printf("Random Data: %d\n", s->data);

    Strategy strategies[] = {add, subtract, multiply, divide};
    int choice = rand() % 4;
    strategies[choice](s->data, 5);

    return 0;
}