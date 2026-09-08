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

void setValue(int value) {
    getInstance()->value = value;
}

int getValue() {
    return getInstance()->value;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;

    setValue(randomValue);
    printf("Random Value: %d\n", getValue());

    return 0;
}