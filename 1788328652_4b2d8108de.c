#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Problem: Implement a function to generate a random number between 1 and 100 and ensure it's unique each time

int generateUniqueRandomNumber() {
    static int generatedNumbers[100] = {0};
    int randomNumber;
    do {
        randomNumber = rand() % 100 + 1;
    } while (generatedNumbers[randomNumber - 1] != 0);
    generatedNumbers[randomNumber - 1] = 1;
    return randomNumber;
}

int main() {
    srand(time(NULL));

    Singleton *singletonInstance = getInstance();
    printf("Singleton Data: %d\n", singletonInstance->data);

    printf("Unique Random Number: %d\n", generateUniqueRandomNumber());

    return 0;
}