#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct {
    int data[ARRAY_SIZE];
    int count;
    int* (*getRandomElement)(struct Singleton*);
} Singleton;

int* getRandomElement(Singleton* s) {
    return &s->data[rand() % s->count];
}

Singleton* getInstance() {
    static Singleton instance = {{0}, 0, getRandomElement};
    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*createArray)(Singleton*);
} Factory;

void createArray(Singleton* s) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        s->data[i] = rand() % 100;
    }
    s->count = ARRAY_SIZE;
}

Factory* getFactory() {
    static Factory factory = {createArray};
    return &factory;
}

int main() {
    srand(time(NULL));

    Singleton* s = getInstance();
    Factory* f = getFactory();

    f->createArray(s);

    int* randomElement = s->getRandomElement(s);

    printf("Random Element: %d\n", *randomElement);

    return 0;
}