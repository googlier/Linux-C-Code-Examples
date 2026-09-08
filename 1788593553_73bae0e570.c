#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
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
    srand(time(0));
    int randomData = rand() % 100;

    Singleton* singletonInstance = getInstance();
    setData(singletonInstance, randomData);

    printf("Random Data: %d\n", getData(singletonInstance));

    return 0;
}