#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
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

// Strategy design pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void strategy1(void) {
    Singleton* instance = getInstance();
    printf("Strategy 1: Data = %d\n", instance->data);
}

void strategy2(void) {
    Singleton* instance = getInstance();
    printf("Strategy 2: Data = %d\n", instance->data * 2);
}

Strategy strategies[] = { {strategy1}, {strategy2} };

void executeStrategy(int index) {
    strategies[index].execute();
}

int main() {
    srand(time(0));
    int choice = rand() % 2;
    executeStrategy(choice);
    return 0;
}