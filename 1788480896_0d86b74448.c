#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Function to generate random number between 1 and 100
int generateRandomNumber() {
    return rand() % 100 + 1;
}

int main() {
    srand(time(0));
    int randomNumber = generateRandomNumber();
    Singleton* singletonInstance = getInstance(randomNumber);

    printf("Random Number: %d\n", singletonInstance->data);

    return 0;
}