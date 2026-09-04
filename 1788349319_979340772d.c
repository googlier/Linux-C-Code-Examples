#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
#define INSTANCE Singleton getInstance()

typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.instance = &instance;
    return &instance;
}

void setData(Singleton *s, int value) {
    s->data = value;
}

int getData(Singleton *s) {
    return s->data;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % SIZE;

    INSTANCE->instance = INSTANCE;
    setData(INSTANCE, randomValue);

    printf("Random Value: %d\n", getData(INSTANCE));

    return 0;
}