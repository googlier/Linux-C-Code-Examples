#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
    }
    return instance;
}

void setSingletonData(int value) {
    getInstance()->data = value;
}

int getSingletonData() {
    return getInstance()->data;
}

// Problem: Implement a function to generate a random number and set it to the singleton instance
void generateRandomNumber() {
    srand(time(NULL));
    int randomNumber = rand() % 100;
    setSingletonData(randomNumber);
}

int main() {
    generateRandomNumber();
    printf("Random number set in singleton instance: %d\n", getSingletonData());
    return 0;
}