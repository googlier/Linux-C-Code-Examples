#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*getInstance)(void);
} Singleton;

int singletonInstanceValue = 0;
Singleton* getInstance() {
    static Singleton instance = {singletonInstanceValue, getInstance};
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    int (*execute)(int);
} Strategy;

int strategyA(int x) {
    return x * 2;
}

int strategyB(int x) {
    return x + 10;
}

Strategy* getStrategy(char choice) {
    if (choice == 'A') {
        return (Strategy*)&strategyA;
    } else {
        return (Strategy*)&strategyB;
    }
}

int main() {
    srand(time(NULL));

    // Generate a random number between 1 and 100
    int randomNumber = rand() % 100 + 1;

    // Randomly choose a strategy
    char choice = (rand() % 2) ? 'A' : 'B';
    Strategy* strategy = getStrategy(choice);

    // Get Singleton instance
    Singleton* singleton = getInstance();
    singleton->value = randomNumber;

    // Execute the strategy on the Singleton value
    int result = strategy->execute(singleton->value);

    printf("Random Number: %d\n", singleton->value);
    printf("Strategy: %c\n", choice);
    printf("Result: %d\n", result);

    return 0;
}