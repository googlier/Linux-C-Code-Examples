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
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Problem: Implement a function that uses the Singleton design pattern to generate a random number between 0 and 100 and returns it.

int getRandomNumber() {
    struct Singleton* singleton = getInstance();
    return singleton->data;
}

int main() {
    srand(time(NULL));
    int randomNumber = getRandomNumber();
    printf("Random Number: %d\n", randomNumber);
    freeInstance();
    return 0;
}