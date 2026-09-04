#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design pattern: Singleton
// Objective: Create a program that generates a random number and ensures that only one instance of the number is generated per program execution

typedef struct {
    int randomNumber;
} RandomNumberGenerator;

RandomNumberGenerator* getInstance() {
    static RandomNumberGenerator* instance = NULL;
    if (instance == NULL) {
        instance = (RandomNumberGenerator*)malloc(sizeof(RandomNumberGenerator));
        srand(time(NULL));
        instance->randomNumber = rand();
    }
    return instance;
}

int getRandomNumber() {
    return getInstance()->randomNumber;
}

int main() {
    int randomNumber = getRandomNumber();
    printf("Random Number: %d\n", randomNumber);
    return 0;
}