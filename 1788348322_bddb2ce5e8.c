#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int id;
} Object;

Object* objectList[MAX_OBJECTS];
int objectCount = 0;

Object* getObject(int id) {
    for (int i = 0; i < objectCount; i++) {
        if (objectList[i]->id == id) {
            return objectList[i];
        }
    }
    if (objectCount < MAX_OBJECTS) {
        Object* newObj = (Object*)malloc(sizeof(Object));
        newObj->id = id;
        objectList[objectCount++] = newObj;
        return newObj;
    }
    return NULL;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int, int);
} Strategy;

void addition(int a, int b) {
    printf("Result: %d\n", a + b);
}

void subtraction(int a, int b) {
    printf("Result: %d\n", a - b);
}

Strategy strategies[] = {
    {addition},
    {subtraction}
};

void performOperation(int id, int a, int b) {
    if (id >= 0 && id < sizeof(strategies) / sizeof(strategies[0])) {
        strategies[id].execute(a, b);
    } else {
        printf("Invalid operation\n");
    }
}

int main() {
    srand(time(NULL));
    int id = rand() % 2;
    performOperation(id, 5, 3);
    Object* obj = getObject(id);
    if (obj != NULL) {
        printf("Object ID: %d\n", obj->id);
    }
    return 0;
}