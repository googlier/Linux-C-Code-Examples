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

void setData(Singleton* instance, int data) {
    instance->data = data;
}

int getData(Singleton* instance) {
    return instance->data;
}

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100;

    Singleton* instance = getInstance();
    setData(instance, randomNumber);

    printf("Random number: %d\n", getData(instance));

    return 0;
}