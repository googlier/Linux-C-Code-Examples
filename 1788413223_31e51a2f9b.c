#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static int* instance = NULL;

int* getInstance() {
    if(instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % 100;
    }
    return instance;
}

// Factory Method Pattern
typedef void (*Creator)();

typedef struct {
    Creator create;
} Factory;

void createConcreteProduct1() {
    printf("Concrete Product 1 created\n");
}

void createConcreteProduct2() {
    printf("Concrete Product 2 created\n");
}

Factory factories[2] = {
    {createConcreteProduct1},
    {createConcreteProduct2}
};

// Observer Pattern
typedef void (*UpdateFunction)(int);

typedef struct {
    UpdateFunction update;
} Observer;

Observer observers[2] = {
    {NULL},
    {NULL}
};

void addObserver(Observer* observer) {
    for(int i = 0; i < 2; i++) {
        if(observers[i].update == NULL) {
            observers[i] = *observer;
            return;
        }
    }
}

void notifyObservers(int value) {
    for(int i = 0; i < 2; i++) {
        if(observers[i].update != NULL) {
            observers[i].update(value);
        }
    }
}

// Usage
int main() {
    srand(time(NULL));

    int* singletonValue = getInstance();
    printf("Singleton Value: %d\n", *singletonValue);

    int productType = rand() % 2;
    factories[productType].create();

    Observer observer = {notifyObservers};
    addObserver(&observer);

    int randomValue = rand() % 100;
    printf("Random Value: %d\n", randomValue);
    notifyObservers(randomValue);

    free(singletonValue);
    return 0;
}