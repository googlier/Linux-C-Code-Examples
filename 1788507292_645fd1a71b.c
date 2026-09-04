#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*getInstance)();
    void (*setData)(int);
} Singleton;

Singleton* instance = NULL;

Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->getInstance = getInstance;
        instance->setData = setData;
    }
    return instance;
}

void setData(int value) {
    instance->data = value;
}

// Function to generate random number
int generateRandomNumber() {
    return rand() % 100;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    singleton->setData(generateRandomNumber());
    printf("Random Number: %d\n", singleton->data);
    return 0;
}