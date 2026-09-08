#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int value;
};

struct Singleton* getSingletonInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

void setValue(struct Singleton* instance, int value) {
    instance->value = value;
}

int getValue(struct Singleton* instance) {
    return instance->value;
}

int main() {
    srand(time(NULL));

    struct Singleton* s1 = getSingletonInstance();
    printf("Singleton value: %d\n", getValue(s1));

    struct Singleton* s2 = getSingletonInstance();
    printf("Singleton value: %d\n", getValue(s2));

    setValue(s2, 50);
    printf("Singleton value after setting: %d\n", getValue(s1));

    return 0;
}