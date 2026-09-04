#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*getValue)();
    void (*setValue)(int);
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = 0;
        instance->getValue = &getValue;
        instance->setValue = &setValue;
    }
    return instance;
}

int getValue() {
    return getInstance()->value;
}

void setValue(int v) {
    getInstance()->value = v;
}

int main() {
    srand(time(NULL));
    Singleton* s = getInstance();
    s->setValue(rand() % 100);
    printf("Random Value: %d\n", s->getValue());
    free(s);
    return 0;
}