#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int value;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance(int value) {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = value;
    }
    return instance;
}

// Problem: Implement a function to generate a random number between 1 and 100 and return it
// Solution: Use the Singleton Design Pattern to ensure that the random number generator is a singleton instance
int generateRandomNumber() {
    static int firstTime = 1;
    if (firstTime) {
        srand(time(NULL));
        firstTime = 0;
    }
    struct Singleton* randomGenerator = getInstance(rand() % 100 + 1);
    return randomGenerator->value;
}

int main() {
    int randomNumber = generateRandomNumber();
    printf("Random Number: %d\n", randomNumber);
    return 0;
}