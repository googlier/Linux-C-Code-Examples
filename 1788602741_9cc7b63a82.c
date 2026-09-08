#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Singleton {
    int value;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* Singleton::getInstance(int value) {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = value;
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
    srand(time(0));
    int randomValue = rand() % 100;
    struct Singleton* singleton = Singleton::getInstance(randomValue);
    printf("Random value: %d\n", getValue(singleton));
    setValue(singleton, randomValue * 2);
    printf("Updated value: %d\n", getValue(singleton));
    return 0;
}