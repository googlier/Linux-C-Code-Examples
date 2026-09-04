#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON

#ifdef SINGLETON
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
#endif

int main() {
    srand(time(0));
    int randomNumber = rand() % 100;

#ifdef SINGLETON
    Singleton* singletonInstance = getInstance();
    setData(singletonInstance, randomNumber);
    printf("Random Number: %d\n", getData(singletonInstance));
#endif

    return 0;
}