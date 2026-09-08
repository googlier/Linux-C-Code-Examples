#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX 100

typedef struct {
    int data[MAX];
    int count;
    int* (*getRandom)();
} RandomGenerator;

RandomGenerator* instance = NULL;

RandomGenerator* getInstance() {
    if (instance == NULL) {
        instance = (RandomGenerator*)malloc(sizeof(RandomGenerator));
        instance->count = 0;
        instance->getRandom = NULL;
    }
    return instance;
}

void initializeGenerator(int* seed) {
    if (instance->count == 0) {
        srand(*seed);
        instance->count++;
        instance->getRandom = &getRandomNumber;
    }
}

int getRandomNumber() {
    if (instance->count > 0) {
        return rand() % MAX;
    }
    return -1;
}

// Problem: Generate a random number between 0 and 99 and print it

int main() {
    int seed = time(NULL);
    initializeGenerator(&seed);
    int randomNum = instance->getRandom();
    printf("Random Number: %d\n", randomNum);
    return 0;
}