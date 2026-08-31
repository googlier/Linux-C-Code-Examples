#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(void);
} Strategy;

void strategyA(void) {
    printf("Executing Strategy A\n");
}

void strategyB(void) {
    printf("Executing Strategy B\n");
}

Strategy* getStrategy(int choice) {
    if (choice == 1) {
        return (Strategy*)&strategyA;
    } else {
        return (Strategy*)&strategyB;
    }
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* instance = getInstance();
    printf("Singleton Data: %d\n", instance->data);

    // Strategy Pattern Usage
    int choice = rand() % 2 + 1;
    Strategy* strategy = getStrategy(choice);
    strategy->execute();

    return 0;
}