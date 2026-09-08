#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

void setSingletonValue(int value) {
    getInstance()->value = value;
}

int getSingletonValue() {
    return getInstance()->value;
}

int main() {
    srand(time(0));
    int randomValue = rand() % 100;
    setSingletonValue(randomValue);
    printf("Singleton value: %d\n", getSingletonValue());
    return 0;
}