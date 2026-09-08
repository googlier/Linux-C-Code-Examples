#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
    }
    return instance;
}

// Function to generate a random number
int generateRandomNumber() {
    srand(time(0));
    return rand() % 100;
}

// Main function
int main() {
    Singleton* singletonInstance = getInstance();
    int randomNumber = generateRandomNumber();
    singletonInstance->data = randomNumber;
    printf("Random Number: %d\n", singletonInstance->data);
    return 0;
}