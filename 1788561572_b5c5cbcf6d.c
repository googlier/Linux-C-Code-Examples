#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10
typedef struct Singleton {
    int data;
    struct Singleton* instance;
    int (*createInstance)(struct Singleton*);
} Singleton;

int createInstance(Singleton* self) {
    if (self->instance == NULL) {
        self->instance = self;
        self->data = rand() % 100;
    }
    return 0;
}

Singleton* getInstance(Singleton* self) {
    if (self->instance == NULL) {
        self->createInstance(self);
    }
    return self->instance;
}

// Factory Design Pattern
typedef struct Factory {
    Singleton* (*create)(struct Factory*);
} Factory;

Singleton* createSingletonFactory(Factory* self) {
    return getInstance(self->create(self));
}

// Usage
int main() {
    srand(time(0));

    Singleton singleton = {0, NULL, createInstance};
    Factory factory = {createSingletonFactory};

    Singleton* instance = getInstance(&singleton);
    printf("Singleton Data: %d\n", instance->data);

    return 0;
}