#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
static struct Singleton {
    int value;
} *instance = NULL;

struct Singleton* getSingletonInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = 0;
    }
    return instance;
}

void incrementValue() {
    struct Singleton* s = getSingletonInstance();
    s->value++;
}

void printValue() {
    struct Singleton* s = getSingletonInstance();
    printf("Value: %d\n", s->value);
}

int main() {
    srand(time(NULL));
    int operations = rand() % 10 + 1;

    for (int i = 0; i < operations; i++) {
        if (rand() % 2 == 0) {
            incrementValue();
        } else {
            printValue();
        }
    }

    return 0;
}