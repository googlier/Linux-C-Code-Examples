#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton *instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*) malloc(sizeof(struct Singleton));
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

// Problem: Implement a function that sets and gets a random number within a given range using the Singleton pattern

int main() {
    srand(time(0));
    int min = 10, max = 100;
    int randomNum = (rand() % (max - min + 1)) + min;

    setData(randomNum);
    printf("Random Number: %d\n", getData());

    return 0;
}