#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instance->instance = instance;
    }
    return instance;
}

// Factory Method Pattern
typedef struct Creator {
    virtual Singleton* factoryMethod(int value) = 0;
    virtual void display() = 0;
} Creator;

typedef struct ConcreteCreator : public Creator {
    Singleton* factoryMethod(int value) {
        return getInstance(value);
    }

    void display() {
        Singleton* instance = factoryMethod(rand() % 100);
        printf("Singleton value: %d\n", instance->value);
    }
} ConcreteCreator;

int main() {
    srand(time(NULL));
    ConcreteCreator creator;
    creator.display();
    return 0;
}