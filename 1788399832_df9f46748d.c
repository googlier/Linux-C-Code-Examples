#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton *instance = NULL;

struct Singleton {
    int value;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        if (instance == NULL) {
            printf("Memory allocation failed\n");
            exit(1);
        }
        instance->value = rand() % 100;
    }
    return instance;
}

void setValue(int val) {
    getInstance()->value = val;
}

int getValue() {
    return getInstance()->value;
}

int main() {
    srand(time(0));
    setValue(42);
    printf("Random Value: %d\n", getValue());
    return 0;
}