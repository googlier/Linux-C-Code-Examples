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
        singleton.instance->value = rand() % 100;
    }
    return singleton.instance;
}

int main() {
    srand(time(NULL));
    struct Singleton* instance = getInstance();
    printf("Singleton Value: %d\n", instance->value);
    return 0;
}