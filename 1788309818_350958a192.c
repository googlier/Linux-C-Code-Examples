#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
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
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void add(int data) {
    Singleton* instance = getInstance();
    instance->data += data;
    printf("Added %d. Data = %d\n", data, instance->data);
}

void subtract(int data) {
    Singleton* instance = getInstance();
    instance->data -= data;
    printf("Subtracted %d. Data = %d\n", data, instance->data);
}

Strategy strategies[] = { {add}, {subtract} };

int main() {
    srand(time(NULL));
    Strategy* strategy = strategies[rand() % 2];
    strategy->execute(rand() % 10);
    return 0;
}