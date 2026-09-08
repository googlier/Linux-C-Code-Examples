#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Singleton Pattern
typedef struct {
    int number;
    int (*generateNumber)(void);
} Singleton;

Singleton* singletonInstance = NULL;

Singleton* getInstance() {
    if (singletonInstance == NULL) {
        singletonInstance = (Singleton*)malloc(sizeof(Singleton));
        singletonInstance->number = 0;
        singletonInstance->generateNumber = (int (*)(void))rand;
    }
    return singletonInstance;
}

int generateRandomNumber() {
    Singleton* instance = getInstance();
    instance->number = instance->generateNumber() % MAX_NUM;
    return instance->number;
}

int main() {
    srand(time(0));
    int randomNum = generateRandomNumber();
    printf("Random Number: %d\n", randomNum);
    return 0;
}