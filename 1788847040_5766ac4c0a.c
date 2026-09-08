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
        instance->data = 0;
    }
    return instance;
}

void setData(Singleton *s, int value) {
    s->data = value;
}

int getData(Singleton *s) {
    return s->data;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;

    Singleton *singletonInstance = getInstance();
    setData(singletonInstance, randomValue);

    printf("Random Value: %d\n", getData(singletonInstance));

    return 0;
}