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
    srand(time(0));
    int randomValue = rand() % 100;
    
    Singleton* singletonInstance = getInstance();
    setData(singletonInstance, randomValue);
    
    printf("Random Value: %d\n", getData(singletonInstance));
    
    return 0;
}