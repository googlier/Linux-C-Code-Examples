#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getSingleton() {
    static Singleton instance;
    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*create)();
} Factory;

void createA() {
    printf("Creating object A\n");
}

void createB() {
    printf("Creating object B\n");
}

Factory* getFactory(char type) {
    static Factory factoryA = {createA};
    static Factory factoryB = {createB};
    if (type == 'A') return &factoryA;
    else if (type == 'B') return &factoryB;
    return NULL;
}

int main() {
    srand(time(0));
    char type = rand() % 2 ? 'A' : 'B';
    Factory* factory = getFactory(type);
    factory->create();
    Singleton* singleton = getSingleton();
    singleton->data = 42;
    printf("Singleton data: %d\n", singleton->data);
    return 0;
}