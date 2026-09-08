#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A: %d\n", data * 2);
}

void strategyB(int data) {
    printf("Strategy B: %d\n", data + 10);
}

Strategy getStrategy(char choice) {
    if (choice == 'A') {
        Strategy strategy = {strategyA};
        return strategy;
    } else if (choice == 'B') {
        Strategy strategy = {strategyB};
        return strategy;
    }
    Strategy strategy = {NULL};
    return strategy;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    char choice;
    printf("Choose Strategy (A or B): ");
    scanf(" %c", &choice);
    Strategy strategy = getStrategy(choice);
    if (strategy.execute) {
        strategy.execute(singleton->data);
    } else {
        printf("Invalid Choice\n");
    }

    return 0;
}