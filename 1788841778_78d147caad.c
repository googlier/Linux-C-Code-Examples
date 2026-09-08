#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.data = rand() % 100;
    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*generate)(int*);
} Shape;

void Circle_generate(int* data) {
    *data = rand() % 100;
}

void Square_generate(int* data) {
    *data = rand() % 100;
}

Shape shapes[] = { {Circle_generate}, {Square_generate} };

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void Strategy_execute(Strategy* strategy, int data) {
    strategy->execute(data);
}

void Strategy_print(int data) {
    printf("Data: %d\n", data);
}

Strategy strategies[] = { {Strategy_print} };

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    int data = singleton->data;

    Shape* shape = &shapes[rand() % 2];
    shape->generate(&data);

    Strategy* strategy = &strategies[rand() % 1];
    Strategy_execute(strategy, data);

    return 0;
}