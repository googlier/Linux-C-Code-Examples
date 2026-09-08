#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton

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
    srand(time(0));
    setValue(rand() % 100);
    printf("Random Value: %d\n", getValue());
    return 0;
}