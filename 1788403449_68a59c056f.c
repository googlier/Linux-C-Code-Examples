#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Design Pattern
typedef struct {
    int (*generateNumber)();
} NumberGenerator;

NumberGenerator* getRandomNumberGenerator() {
    srand(time(NULL));
    int choice = rand() % 3;
    if (choice == 0) {
        NumberGenerator* generator = (NumberGenerator*)malloc(sizeof(NumberGenerator));
        generator->generateNumber = rand;
        return generator;
    } else if (choice == 1) {
        NumberGenerator* generator = (NumberGenerator*)malloc(sizeof(NumberGenerator));
        generator->generateNumber = rand;
        return generator;
    } else {
        NumberGenerator* generator = (NumberGenerator*)malloc(sizeof(NumberGenerator));
        generator->generateNumber = rand;
        return generator;
    }
}

int main() {
    NumberGenerator* generator = getRandomNumberGenerator();
    int number = generator->generateNumber();
    printf("Random Number: %d\n", number);
    free(generator);
    return 0;
}