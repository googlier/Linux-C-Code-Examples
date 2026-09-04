#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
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
    Singleton* s1 = getInstance();
    printf("Value: %d\n", getValue(s1));
    setValue(s1, 42);
    printf("New Value: %d\n", getValue(s1));
    return 0;
}