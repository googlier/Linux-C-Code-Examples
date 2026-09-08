#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->instance = instance;
    }
    return instance;
}

void setData(Singleton *singleton, int data) {
    singleton->data = data;
}

int getData(Singleton *singleton) {
    return singleton->data;
}

int main() {
    srand(time(0));
    int randomData = rand() % 100;

    Singleton *singleton = getInstance();
    setData(singleton, randomData);
    int result = getData(singleton);

    printf("Random Data: %d\n", result);

    free(singleton);
    return 0;
}