#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int value;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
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
    printf("Singleton value: %d\n", getValue());
    return 0;
}