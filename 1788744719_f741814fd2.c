#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int data;
} Singleton;

static Singleton* instance = NULL;

Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance == NULL) {
            printf("Memory allocation failed\n");
            exit(1);
        }
        instance->data = rand() % 100;
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategy1(int data) {
    printf("Strategy 1: Data = %d\n", data);
}

void strategy2(int data) {
    printf("Strategy 2: Data = %d\n", data * 2);
}

Strategy strategies[MAX_OBJECTS];

void setStrategy(int index, Strategy* strategy) {
    if (index >= 0 && index < MAX_OBJECTS) {
        strategies[index] = *strategy;
    }
}

void executeStrategy(int index, int data) {
    if (index >= 0 && index < MAX_OBJECTS) {
        strategies[index].execute(data);
    }
}

int main() {
    srand(time(NULL));

    int numObjects = rand() % MAX_OBJECTS + 1;

    Strategy strategy1Obj = {strategy1};
    Strategy strategy2Obj = {strategy2};

    for (int i = 0; i < numObjects; i++) {
        setStrategy(i, &strategy1Obj);
    }

    for (int i = numObjects; i < MAX_OBJECTS; i++) {
        setStrategy(i, &strategy2Obj);
    }

    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    for (int i = 0; i < MAX_OBJECTS; i++) {
        executeStrategy(i, singleton->data);
    }

    freeInstance();

    return 0;
}