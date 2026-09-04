#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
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
int generateRandomNumber(int min, int max) {
    return min + rand() % (max - min + 1);
}

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    int randomNumber = generateRandomNumber(1, 100);

    printf("Random Number: %d\n", randomNumber);
    printf("Singleton Data: %d\n", singleton->data);

    singleton->data = randomNumber;

    printf("Singleton Data after assignment: %d\n", singleton->data);

    return 0;
}