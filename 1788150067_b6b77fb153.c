#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Executing strategy A with data: %d\n", data);
}

void strategyB(int data) {
    printf("Executing strategy B with data: %d\n", data);
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    Strategy strategies[2] = {
        {strategyA},
        {strategyB}
    };

    int data = rand() % 100;
    Singleton *singleton = getInstance(data);
    printf("Singleton data: %d\n", singleton->data);

    strategies[choice].execute(data);

    return 0;
}