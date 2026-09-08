#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static int instance = -1;

int getInstance() {
    if (instance == -1) {
        instance = rand() % 100;
    }
    return instance;
}

// Strategy Pattern
typedef struct Strategy {
    int (*execute)(int);
} Strategy;

int multiplyByTwo(int num) {
    return num * 2;
}

int multiplyByThree(int num) {
    return num * 3;
}

Strategy strategy1 = {multiplyByTwo};
Strategy strategy2 = {multiplyByThree};

// Factory Pattern
typedef struct Factory {
    Strategy (*createStrategy)(void);
} Factory;

Factory factory1 = {multiplyByTwo};
Factory factory2 = {multiplyByThree};

int main() {
    srand(time(0));
    int choice = rand() % 2;
    Strategy *strategy;

    if (choice == 0) {
        strategy = &strategy1;
    } else {
        strategy = &strategy2;
    }

    int number = getInstance();
    int result = strategy->execute(number);

    printf("Number: %d, Result: %d\n", number, result);

    return 0;
}