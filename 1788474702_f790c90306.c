#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int value;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = 0;
    }
    return instance;
}

void setValue(struct Singleton* singleton, int value) {
    singleton->value = value;
}

int getValue(struct Singleton* singleton) {
    return singleton->value;
}

void destroyInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(NULL));

    struct Singleton* singleton = getInstance();
    setValue(singleton, rand() % 100);

    printf("Singleton Value: %d\n", getValue(singleton));

    destroyInstance();

    return 0;
}