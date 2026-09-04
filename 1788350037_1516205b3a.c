#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategy1(int data) {
    printf("Strategy 1: %d * 2 = %d\n", data, data * 2);
}

void strategy2(int data) {
    printf("Strategy 2: %d + 10 = %d\n", data, data + 10);
}

Strategy strategies[2] = {
    {strategy1},
    {strategy2}
};

int main() {
    srand(time(NULL));

    // Singleton Usage
    Singleton *singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Strategy Usage
    int index = rand() % 2;
    strategies[index].execute(singleton->data);

    return 0;
}