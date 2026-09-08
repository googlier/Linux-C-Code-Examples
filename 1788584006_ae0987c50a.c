#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int id;
    int data;
} Object;

Object* ObjectManager[MAX_OBJECTS];
int objectCount = 0;

Object* getObject(int id) {
    for (int i = 0; i < objectCount; i++) {
        if (ObjectManager[i]->id == id) {
            return ObjectManager[i];
        }
    }
    if (objectCount < MAX_OBJECTS) {
        Object* newObj = (Object*)malloc(sizeof(Object));
        newObj->id = id;
        newObj->data = rand() % 100;
        ObjectManager[objectCount++] = newObj;
        return newObj;
    }
    return NULL;
}

void freeObjects() {
    for (int i = 0; i < objectCount; i++) {
        free(ObjectManager[i]);
    }
    objectCount = 0;
}

// Problem: Implement a function that generates and returns the sum of the first n Fibonacci numbers using a Singleton pattern.

int fibonacci(int n) {
    if (n <= 0) return 0;
    if (n == 1) return 1;

    Object* fib1 = getObject(1);
    Object* fib2 = getObject(2);

    if (!fib1 || !fib2) return -1;

    fib1->data = 0;
    fib2->data = 1;

    for (int i = 3; i <= n; i++) {
        Object* fib = getObject(i);
        if (!fib) return -1;
        int sum = fib1->data + fib2->data;
        fib1->data = fib2->data;
        fib2->data = sum;
    }

    return fib2->data;
}

int main() {
    srand(time(NULL));
    int n = 10;
    int sum = fibonacci(n);
    if (sum != -1) {
        printf("Sum of first %d Fibonacci numbers: %d\n", n, sum);
    } else {
        printf("Error: Unable to calculate Fibonacci numbers.\n");
    }
    freeObjects();
    return 0;
}