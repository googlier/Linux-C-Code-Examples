#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
    int count;
} Singleton;

static Singleton* instance = NULL;

Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->count = 0;
    }
    return instance;
}

// Factory Design Pattern
typedef struct {
    int id;
    void (*create)();
} FactoryMethod;

void createCircle() {
    printf("Creating a Circle\n");
}

void createSquare() {
    printf("Creating a Square\n");
}

FactoryMethod factoryMethods[] = {
    {1, createCircle},
    {2, createSquare},
};

FactoryMethod* getFactoryMethod(int id) {
    for (int i = 0; i < 2; i++) {
        if (factoryMethods[i].id == id) {
            return &factoryMethods[i];
        }
    }
    return NULL;
}

int main() {
    srand(time(0));
    int choice = rand() % 2 + 1;
    FactoryMethod* factoryMethod = getFactoryMethod(choice);
    if (factoryMethod != NULL) {
        factoryMethod->create();
    } else {
        printf("Invalid choice\n");
    }

    Singleton* singleton = getInstance();
    singleton->data = 42;
    singleton->count++;

    printf("Singleton data: %d\n", singleton->data);
    printf("Singleton count: %d\n", singleton->count);

    return 0;
}