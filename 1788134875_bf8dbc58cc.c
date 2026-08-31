```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
static int instance = 0;

int getInstance() {
    if (instance == 0) {
        instance = 1;
        srand(time(0));
    }
    return instance;
}

// Factory Pattern Implementation
typedef struct {
    int (*generateNumber)();
} NumberGenerator;

NumberGenerator* createNumberGenerator(int (*generateNumber)()) {
    NumberGenerator* factory = (NumberGenerator*)malloc(sizeof(NumberGenerator));
    factory->generateNumber = generateNumber;
    return factory;
}

int generateRandomNumber() {
    return rand() % 100 + 1;
}

// Strategy Pattern Implementation
typedef struct {
    void (*execute)();
} Strategy;

void executeNumberGenerator(NumberGenerator* factory, Strategy* strategy) {
    int randomNumber = factory->generateNumber();
    strategy->execute(randomNumber);
}

void printNumber(int number) {
    printf("Generated Number: %d\n", number);
}

int main() {
    NumberGenerator* factory = createNumberGenerator(generateRandomNumber);
    Strategy strategy = {printNumber};
    executeNumberGenerator(factory, &strategy);
    free(factory);
    return 0;
}
```