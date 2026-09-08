#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define GET_INSTANCE Singleton* getInstance() { static Singleton instance; return &instance; }

typedef struct {
    GET_INSTANCE
    int value;
    void setValue(int v) { value = v; }
    int getValue() { return value; }
} Singleton;

// Factory Design Pattern
typedef struct {
    int (*createInstance) (int);
} Factory;

int createInstanceImpl(int v) {
    Singleton* instance = Singleton::getInstance();
    instance->setValue(v);
    return instance->getValue();
}

Factory factory = { createInstanceImpl };

int main() {
    srand(time(0));
    int randomValue = rand() % 100;
    int result = factory.createInstance(randomValue);
    printf("Random Value: %d\n", result);
    return 0;
}