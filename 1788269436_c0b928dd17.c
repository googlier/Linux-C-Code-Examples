#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

Strategy* getStrategy(char* type) {
    if (strcmp(type, "A") == 0) {
        static Strategy strategyAObj = {strategyA};
        return &strategyAObj;
    } else if (strcmp(type, "B") == 0) {
        static Strategy strategyBObj = {strategyB};
        return &strategyBObj;
    }
    return NULL;
}

int main() {
    Singleton* singleton = getInstance();
    singleton->data = 42;
    printf("Singleton Data: %d\n", singleton->data);

    char* strategyType = "A"; // Randomly chosen strategy
    Strategy* strategy = getStrategy(strategyType);
    if (strategy != NULL) {
        strategy->execute();
    } else {
        printf("Invalid Strategy Type\n");
    }

    return 0;
}