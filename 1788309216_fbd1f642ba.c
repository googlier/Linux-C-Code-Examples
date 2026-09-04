#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

void setValue(Singleton* s, int v) {
    s->value = v;
}

int getValue(Singleton* s) {
    return s->value;
}

int main() {
    srand(time(0));
    int randomValue = rand() % 100;
    Singleton* singleton = getInstance();
    setValue(singleton, randomValue);
    printf("Singleton Value: %d\n", getValue(singleton));
    return 0;
}