#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define Singleton static

Singleton class RandomNumberGenerator {
private:
    static RandomNumberGenerator* instance;
    int value;

    RandomNumberGenerator() {
        srand(time(NULL));
        value = rand() % 100;
    }

public:
    static RandomNumberGenerator* getInstance() {
        if (instance == NULL) {
            instance = new RandomNumberGenerator();
        }
        return instance;
    }

    int getValue() {
        return value;
    }
};

RandomNumberGenerator* RandomNumberGenerator::instance = NULL;

int main() {
    RandomNumberGenerator* rng = RandomNumberGenerator::getInstance();
    int randomNumber = rng->getValue();
    printf("Random Number: %d\n", randomNumber);
    return 0;
}