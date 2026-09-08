#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int, int);
} Strategy;

void add(int a, int b) {
    printf("Result: %d\n", a + b);
}

void subtract(int a, int b) {
    printf("Result: %d\n", a - b);
}

Strategy* getStrategy(int choice) {
    static Strategy addStrategy = {add};
    static Strategy subStrategy = {subtract};
    if (choice == 1) return &addStrategy;
    return &subStrategy;
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2 + 1;
    int a = rand() % 100;
    int b = rand() % 100;

    Singleton* singleton = getInstance();
    singleton->value = choice;

    Strategy* strategy = getStrategy(singleton->value);
    strategy->execute(a, b);

    return 0;
}