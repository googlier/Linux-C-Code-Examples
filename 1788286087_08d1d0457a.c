#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct Singleton {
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
    srand(time(0));
    int randomValue = rand() % 100;
    Singleton* instance = getInstance();
    setData(instance, randomValue);
    printf("Random Value: %d\n", getData(instance));
    return 0;
}