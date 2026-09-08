#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int value;
} Object;

Object* getObject(int index) {
    static Object objects[MAX_OBJECTS];
    static int initialized = 0;
    if (!initialized) {
        for (int i = 0; i < MAX_OBJECTS; i++) {
            objects[i].value = rand() % 100;
        }
        initialized = 1;
    }
    if (index >= 0 && index < MAX_OBJECTS) {
        return &objects[index];
    }
    return NULL;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void strategyA(void) {
    printf("Executing strategy A\n");
}

void strategyB(void) {
    printf("Executing strategy B\n");
}

Strategy strategies[] = {strategyA, strategyB};
int strategyIndex = 0;

void executeStrategy(void) {
    strategies[strategyIndex % 2]();
    strategyIndex++;
}

int main() {
    srand(time(NULL));

    int index = rand() % MAX_OBJECTS;
    Object* obj = getObject(index);
    if (obj) {
        printf("Object value: %d\n", obj->value);
    } else {
        printf("Invalid object index\n");
    }

    executeStrategy();

    return 0;
}