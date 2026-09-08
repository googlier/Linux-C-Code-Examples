#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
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
    srand(time(0));

    Singleton *s = getInstance(rand() % 100);
    printf("Initial value: %d\n", getValue(s));

    setValue(s, rand() % 100);
    printf("Updated value: %d\n", getValue(s));

    free(s);

    return 0;
}