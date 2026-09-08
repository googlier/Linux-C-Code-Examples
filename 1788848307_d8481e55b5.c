#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

void setValue(int value) {
    getInstance()->value = value;
}

int getValue() {
    return getInstance()->value;
}

int main() {
    srand(time(NULL));

    Singleton* s1 = getInstance();
    printf("Value: %d\n", getValue());

    setValue(42);
    printf("Updated Value: %d\n", getValue());

    Singleton* s2 = getInstance();
    printf("Value via s2: %d\n", s2->value);

    free(s1);

    return 0;
}