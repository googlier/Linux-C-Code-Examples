#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
    }
    return instance;
}

void setData(Singleton* instance, int data) {
    instance->data = data;
}

int getData(Singleton* instance) {
    return instance->data;
}

// Problem: Generate a random number between 1 and 100 and store it in the singleton instance

int main() {
    srand(time(NULL));
    int randomNum = rand() % 100 + 1;

    Singleton* singleton = getInstance();
    setData(singleton, randomNum);

    printf("Random Number: %d\n", getData(singleton));

    return 0;
}