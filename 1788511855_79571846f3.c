#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance = instance;
    }
    return instance;
}

void setValue(Singleton *s, int value) {
    s->value = value;
}

int getValue(Singleton *s) {
    return s->value;
}

int main() {
    srand(time(NULL));
    Singleton *s = getInstance();
    setValue(s, rand() % 100);
    printf("Random value: %d\n", getValue(s));
    free(s);
    return 0;
}