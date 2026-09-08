#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE static __attribute__((init_priority(101))) mySingleton = {0}

typedef struct {
    int value;
    int (*getValue)(void);
    void (*setValue)(int);
} Singleton;

Singleton mySingleton;

int getSingletonValue(void) {
    return mySingleton.value;
}

void setSingletonValue(int value) {
    mySingleton.value = value;
}

// Singleton Pattern Initialization
SINGLETON_INSTANCE {
    mySingleton.value = 0;
    mySingleton.getValue = getSingletonValue;
    mySingleton.setValue = setSingletonValue;
}

int main() {
    srand(time(0));
    int randomValue = rand() % 100;
    mySingleton.setValue(randomValue);
    printf("Singleton Value: %d\n", mySingleton.getValue());
    return 0;
}