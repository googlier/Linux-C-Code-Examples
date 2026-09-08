#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
    struct Singleton* (*getInstance)();
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = 0;
        instance->getInstance = getInstance;
    }
    return instance;
}

void setData(int data) {
    getInstance()->data = data;
}

int getData() {
    return getInstance()->data;
}

// Problem: Generate a random number between 1 and 100 and set it as data in the Singleton instance

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100 + 1;
    setData(randomNumber);
    printf("Random number set in Singleton: %d\n", getData());
    return 0;
}