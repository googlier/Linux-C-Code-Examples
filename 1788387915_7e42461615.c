#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int id;
} Singleton;

static Singleton* instance = NULL;

Singleton* getInstance() {
    if (instance == NULL) {
        if (MAX_INSTANCES > 0) {
            instance = (Singleton*)malloc(sizeof(Singleton));
            instance->id = rand() % 100;
        }
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Problem: Generate a random number between 1 and 100 and return it

int generateRandomNumber() {
    return rand() % 100 + 1;
}

int main() {
    srand(time(0));

    Singleton* mySingleton = getInstance();
    printf("Singleton ID: %d\n", mySingleton->id);

    int randomNumber = generateRandomNumber();
    printf("Random Number: %d\n", randomNumber);

    freeInstance();

    return 0;
}