#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int value;
    struct Singleton* instance[MAX_INSTANCES];
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int count = 0;
    if (count < MAX_INSTANCES) {
        instance.instance[count++] = &instance;
        return &instance;
    }
    return NULL;
}

void setValue(Singleton* s, int value) {
    if (s != NULL) {
        s->value = value;
    }
}

int getValue(Singleton* s) {
    if (s != NULL) {
        return s->value;
    }
    return -1;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;

    Singleton* singleton = getInstance();
    if (singleton != NULL) {
        setValue(singleton, randomValue);
        printf("Singleton value: %d\n", getValue(singleton));
    } else {
        printf("Failed to get singleton instance\n");
    }

    return 0;
}