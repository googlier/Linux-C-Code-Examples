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

void setData(int value) {
    getInstance()->data = value;
}

int getData() {
    return getInstance()->data;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;

    setData(randomValue);
    printf("Random value: %d\n", getData());

    return 0;
}