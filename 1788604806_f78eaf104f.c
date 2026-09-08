#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE Singleton* getInstance()

typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

INSTANCE {
    if (!instance) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

void setValue(Singleton* s, int val) {
    s->value = val;
}

int getValue(Singleton* s) {
    return s->value;
}

int main() {
    srand(time(NULL));
    INSTANCE s = getInstance();
    printf("Initial value: %d\n", getValue(s));
    setValue(s, 42);
    printf("Updated value: %d\n", getValue(s));
    free(s);
    return 0;
}