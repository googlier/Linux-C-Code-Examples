#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 5

typedef struct {
    int value;
    int index;
} Object;

Object* SingletonInstance[MAX_OBJECTS] = {NULL};

Object* GetSingletonObject(int index) {
    if (index < 0 || index >= MAX_OBJECTS) return NULL;
    if (SingletonInstance[index] == NULL) {
        SingletonInstance[index] = (Object*)malloc(sizeof(Object));
        SingletonInstance[index]->index = index;
        SingletonInstance[index]->value = rand() % 100;
    }
    return SingletonInstance[index];
}

// Strategy Design Pattern
typedef struct {
    void (*Display)(Object* obj);
} Strategy;

void DisplayValue(Object* obj) {
    printf("Value: %d\n", obj->value);
}

void DisplayIndex(Object* obj) {
    printf("Index: %d\n", obj->index);
}

Strategy strategies[2] = {
    {DisplayValue},
    {DisplayIndex}
};

// Factory Design Pattern
typedef Object* (*FactoryMethod)(int);

Object* CreateObject(int index, FactoryMethod factory) {
    return factory(index);
}

int main() {
    srand(time(0));

    int choice = rand() % 2;

    FactoryMethod factory = (choice == 0) ? GetSingletonObject : CreateObject;
    Strategy* strategy = &strategies[choice];

    Object* obj = factory(rand() % MAX_OBJECTS, factory);

    strategy->Display(obj);

    for (int i = 0; i < MAX_OBJECTS; i++) {
        if (SingletonInstance[i] != NULL) {
            free(SingletonInstance[i]);
            SingletonInstance[i] = NULL;
        }
    }

    return 0;
}