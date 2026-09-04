#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton {
    int value;
    struct Singleton *instance;
} singleton;

struct Singleton* getInstance() {
    if (singleton.instance == NULL) {
        singleton.instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        singleton.value = rand() % 100;
    }
    return singleton.instance;
}

void freeInstance() {
    free(singleton.instance);
}

int main() {
    srand(time(0));

    struct Singleton* instance1 = getInstance();
    struct Singleton* instance2 = getInstance();

    printf("Value in instance1: %d\n", instance1->value);
    printf("Value in instance2: %d\n", instance2->value);

    if (instance1 == instance2) {
        printf("Singleton pattern is working.\n");
    } else {
        printf("Singleton pattern is not working.\n");
    }

    freeInstance();

    return 0;
}