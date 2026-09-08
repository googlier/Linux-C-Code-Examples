#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Pattern
typedef enum { TYPE_A, TYPE_B } ObjectType;

typedef struct Object {
    int id;
} Object;

Object* createObject(ObjectType type) {
    Object* obj = (Object*)malloc(sizeof(Object));
    if (obj) {
        obj->id = rand() % 100;
    }
    return obj;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Executing strategy A with value: %d\n", value);
}

void strategyB(int value) {
    printf("Executing strategy B with value: %d\n", value);
}

int main() {
    srand(time(0));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance();
    singleton->value = 42;

    // Factory Pattern Usage
    Object* obj = createObject(rand() % 2 == 0 ? TYPE_A : TYPE_B);
    printf("Object ID: %d\n", obj->id);

    // Strategy Pattern Usage
    Strategy strategies[2] = { { strategyA }, { strategyB } };
    int choice = rand() % 2;
    strategies[choice].execute(singleton->value);

    free(obj);
    return 0;
}