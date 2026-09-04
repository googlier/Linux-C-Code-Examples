#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

void setData(int data) {
    getInstance()->data = data;
}

int getData() {
    return getInstance()->data;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void strategy1() {
    printf("Executing Strategy 1\n");
}

void strategy2() {
    printf("Executing Strategy 2\n");
}

void strategy3() {
    printf("Executing Strategy 3\n");
}

Strategy strategies[] = { { strategy1 }, { strategy2 }, { strategy3 } };

void executeStrategy(int index) {
    if (index >= 0 && index < 3) {
        strategies[index].execute();
    } else {
        printf("Invalid strategy index\n");
    }
}

// Main function
int main() {
    srand(time(0));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", getData());
    setData(rand() % 100);
    printf("Updated Singleton Data: %d\n", getData());

    // Strategy Pattern Usage
    executeStrategy(rand() % 3);

    return 0;
}