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
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        if(instance != NULL) {
            instance->data = rand() % 100;
        }
    }
    return instance;
}

void setData(int data) {
    getInstance()->data = data;
}

int getData() {
    return getInstance()->data;
}

// Problem: Generate a random number and store it in a Singleton object. Then, retrieve and print the number.

int main() {
    srand(time(NULL));
    setData(getRandomNumber());
    printf("Random number: %d\n", getData());
    return 0;
}