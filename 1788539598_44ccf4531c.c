#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

void setValue(Singleton *s, int v) {
    s->value = v;
}

int getValue(Singleton *s) {
    return s->value;
}

int main() {
    srand(time(NULL));
    Singleton *s1 = getInstance();
    printf("Initial value: %d\n", getValue(s1));

    setValue(s1, 123);
    printf("Updated value: %d\n", getValue(s1));

    Singleton *s2 = getInstance();
    printf("Singleton value: %d\n", getValue(s2));

    return 0;
}