#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

void setData(Singleton* instance, int value) {
    instance->data = value;
}

int getData(Singleton* instance) {
    return instance->data;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;

    Singleton* singleton = getInstance();
    setData(singleton, randomValue);

    printf("Random Value: %d\n", getData(singleton));

    return 0;
}