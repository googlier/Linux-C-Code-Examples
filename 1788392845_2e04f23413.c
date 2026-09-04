#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
static int* instance = NULL;
int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % 100;
    }
    return instance;
}

// Function to generate random number
int generateRandomNumber() {
    return rand() % 100;
}

int main() {
    srand(time(NULL));
    int* singletonInstance = getInstance();
    printf("Singleton Instance: %d\n", *singletonInstance);
    int randomNumber = generateRandomNumber();
    printf("Random Number: %d\n", randomNumber);
    return 0;
}