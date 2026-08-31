#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int* (*getValue)();
    void (*setValue)(int);
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int firstTime = 1;
    if(firstTime) {
        instance.value = 0;
        instance.getValue = &getValue;
        instance.setValue = &setValue;
        firstTime = 0;
    }
    return &instance;
}

int getValue() {
    return getInstance()->value;
}

void setValue(int value) {
    getInstance()->value = value;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    setValue(randomValue);
    printf("Random Value: %d\n", getValue());
    return 0;
}