#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*getData)(struct Singleton*);
    void (*setData)(struct Singleton*, int);
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = rand() % 100;
        instance.getData = [](Singleton* s) -> int { return s->data; };
        instance.setData = [](Singleton* s, int value) { s->data = value; };
        initialized = 1;
    }
    return &instance;
}

// Problem: Generate a random number between 1 and 100 and store it in the Singleton instance. Then, print the number.

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    singleton->setData(singleton, rand() % 100 + 1);
    printf("Random Number: %d\n", singleton->getData(singleton));
    return 0;
}