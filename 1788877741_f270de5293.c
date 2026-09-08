#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define SingletonClassName Singleton
#define SingletonInstance SingletonClassName *getInstance()

typedef struct {
    int data;
} Singleton;

Singleton* SingletonInstance;

Singleton* SingletonClassName::getInstance() {
    if (SingletonInstance == NULL) {
        SingletonInstance = (Singleton*) malloc(sizeof(Singleton));
        SingletonInstance->data = rand() % 100;
    }
    return SingletonInstance;
}

void SingletonClassName::setData(int newData) {
    SingletonInstance->data = newData;
}

int SingletonClassName::getData() {
    return SingletonInstance->data;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = SingletonClassName::getInstance();
    printf("Initial data: %d\n", singleton->getData());

    singleton->setData(42);
    printf("Updated data: %d\n", singleton->getData());

    return 0;
}