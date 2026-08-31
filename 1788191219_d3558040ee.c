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

// Problem: Generate a random number and print it using the Singleton design pattern.

int main() {
    srand(time(NULL));
    struct Singleton* singleton = getInstance();
    singleton->data = rand() % 100;
    printf("Random Number: %d\n", singleton->data);
    return 0;
}