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
    Singleton* instance = getInstance();
    int randomNumber = rand() % 100;
    setData(instance, randomNumber);
    printf("Random Number: %d\n", getData(instance));
    return 0;
}