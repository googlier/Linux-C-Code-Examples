#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*generateRandom)(int);
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0, NULL};
    if (instance.generateRandom == NULL) {
        instance.generateRandom = (int (*)(int))malloc(sizeof(int (*)(int)));
        *instance.generateRandom = (int (*)(int))rand;
        srand(time(NULL));
    }
    return &instance;
}

int getRandomNumber(int max) {
    Singleton* instance = getInstance();
    return (*instance->generateRandom)() % max;
}

int main() {
    int randomNumber = getRandomNumber(100);
    printf("Random Number: %d\n", randomNumber);
    return 0;
}