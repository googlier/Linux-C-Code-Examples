#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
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

// Factory Design Pattern
typedef struct Factory {
    int type;
    void (*create)(int);
} Factory;

void createCircle(int value) {
    printf("Circle created with value: %d\n", value);
}

void createSquare(int value) {
    printf("Square created with value: %d\n", value);
}

Factory* getFactory(int type) {
    static Factory* circleFactory = NULL;
    static Factory* squareFactory = NULL;
    if (type == 1) {
        if (circleFactory == NULL) {
            circleFactory = (Factory*)malloc(sizeof(Factory));
            circleFactory->type = type;
            circleFactory->create = createCircle;
        }
        return circleFactory;
    } else {
        if (squareFactory == NULL) {
            squareFactory = (Factory*)malloc(sizeof(Factory));
            squareFactory->type = type;
            squareFactory->create = createSquare;
        }
        return squareFactory;
    }
}

int main() {
    srand(time(0));

    // Singleton Pattern Usage
    Singleton* singletonInstance = getInstance(rand() % 100);
    printf("Singleton Value: %d\n", singletonInstance->value);

    // Factory Pattern Usage
    int shapeType = rand() % 2 + 1;
    Factory* factory = getFactory(shapeType);
    if (factory) {
        factory->create(rand() % 100);
    }

    return 0;
}