#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

void setData(int newData) {
    getInstance()->data = newData;
}

int getData() {
    return getInstance()->data;
}

int main() {
    srand(time(0));
    Singleton *singleton = getInstance();
    printf("Initial Data: %d\n", getData());

    setData(42);
    printf("Updated Data: %d\n", getData());

    return 0;
}