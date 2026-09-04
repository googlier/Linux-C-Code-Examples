#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
    }
    return instance.instance;
}

void setValue(Singleton* self, int value) {
    self->value = value;
}

int getValue(Singleton* self) {
    return self->value;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    setValue(singleton, rand() % 100);

    printf("Singleton Value: %d\n", getValue(singleton));

    return 0;
}