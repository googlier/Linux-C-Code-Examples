#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Pattern
typedef struct {
    void (*create)(int*);
} Shape;

typedef struct {
    int radius;
} Circle;

typedef struct {
    int width;
    int height;
} Rectangle;

void createCircle(int* area) {
    *area = 3.14 * getInstance()->value * getInstance()->value;
}

void createRectangle(int* area) {
    *area = getInstance()->value * getInstance()->value;
}

Shape shapes[] = {
    {createCircle},
    {createRectangle}
};

// Strategy Pattern
typedef struct {
    void (*strategy)();
} Context;

void strategyOne() {
    printf("Executing strategy one\n");
}

void strategyTwo() {
    printf("Executing strategy two\n");
}

Context context = {strategyOne};

// Observer Pattern
typedef struct {
    void (*update)();
} Observer;

void updateOne() {
    printf("Observer one updated\n");
}

void updateTwo() {
    printf("Observer two updated\n");
}

Observer observers[] = {updateOne, updateTwo};

void notifyObservers() {
    for (int i = 0; i < 2; i++) {
        observers[i].update();
    }
}

// Command Pattern
typedef struct {
    void (*execute)();
} Command;

void executeOne() {
    printf("Command one executed\n");
}

void executeTwo() {
    printf("Command two executed\n");
}

Command commands[] = {executeOne, executeTwo};

void executeCommand(int index) {
    commands[index].execute();
}

int main() {
    srand(time(NULL));
    getInstance()->value = rand() % 10 + 1;

    int area = 0;
    shapes[rand() % 2].create(&area);
    printf("Area: %d\n", area);

    context.strategy();
    notifyObservers();
    executeCommand(rand() % 2);

    return 0;
}