#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
    }
    return instance;
}

void setData(int data) {
    getInstance()->data = data;
}

int getData() {
    return getInstance()->data;
}

void freeInstance() {
    Singleton* instance = getInstance();
    if (instance != NULL) {
        free(instance);
    }
}

int main() {
    srand(time(0));
    int randomValue = rand() % 100;
    setData(randomValue);
    printf("Random Value: %d\n", getData());
    freeInstance();
    return 0;
}