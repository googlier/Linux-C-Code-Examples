#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int instanceCount = 0;

    if (instanceCount < MAX_INSTANCES) {
        instance.data = rand() % 100;
        instanceCount++;
    }

    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*create)();
} Creator;

void createA() {
    Singleton* s = getInstance();
    printf("Singleton Data: %d\n", s->data);
}

void createB() {
    Singleton* s = getInstance();
    printf("Singleton Data: %d\n", s->data);
}

void createC() {
    Singleton* s = getInstance();
    printf("Singleton Data: %d\n", s->data);
}

Creator* factoryMethod(char type) {
    switch(type) {
        case 'A': return (Creator*)createA;
        case 'B': return (Creator*)createB;
        case 'C': return (Creator*)createC;
        default: return NULL;
    }
}

int main() {
    srand(time(0));

    Creator* creatorA = factoryMethod('A');
    Creator* creatorB = factoryMethod('B');
    Creator* creatorC = factoryMethod('C');

    if (creatorA) creatorA();
    if (creatorB) creatorB();
    if (creatorC) creatorC();

    return 0;
}