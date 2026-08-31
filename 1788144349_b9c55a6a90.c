```c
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
        instance->data = rand() % 100;
    }
    return instance;
}

void freeInstance() {
    free(instance);
    instance = NULL;
}

// Problem: Implement a function to find the nth Fibonacci number using the Singleton design pattern

int fibonacci(int n) {
    if (n <= 1) return n;
    struct Singleton* singleton = getInstance();
    int result = singleton->data;
    singleton->data = result + (n - 1);
    return result;
}

int main() {
    srand(time(NULL));
    int n = 10;
    printf("Fibonacci number at position %d is %d\n", n, fibonacci(n));
    freeInstance();
    return 0;
}
```