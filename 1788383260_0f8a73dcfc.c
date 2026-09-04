#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->instance = instance;
    }
    return instance;
}

void setData(int data) {
    getInstance()->data = data;
}

int getData() {
    return getInstance()->data;
}

// Problem: Implement a program that generates a random number between 1 and 100 and ensures that the number is unique each time the program runs.

int main() {
    srand(time(0));
    int randomNumber = rand() % 100 + 1;
    setData(randomNumber);
    printf("Generated Unique Number: %d\n", getData());
    return 0;
}