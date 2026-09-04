#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int instance = 0;

int getInstance() {
    if (instance == 0) {
        instance = 1;
        return 1;
    }
    return 0;
}

// Factory Design Pattern
typedef struct {
    void (*generateNumber)();
} NumberGenerator;

void generateRandomNumber() {
    printf("Random Number: %d\n", rand());
}

NumberGenerator* createNumberGenerator() {
    NumberGenerator* generator = (NumberGenerator*)malloc(sizeof(NumberGenerator));
    generator->generateNumber = generateRandomNumber;
    return generator;
}

int main() {
    srand(time(0));

    if (!getInstance()) {
        printf("Singleton instance already created.\n");
        return 1;
    }

    NumberGenerator* generator = createNumberGenerator();
    generator->generateNumber();

    free(generator);

    return 0;
}