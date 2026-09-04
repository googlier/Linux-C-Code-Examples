#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*getValue)(struct Singleton *);
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

int getValue(Singleton *s) {
    return s->value;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", getValue(singleton));
    return 0;
}