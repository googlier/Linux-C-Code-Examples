#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

struct Singleton {
    int value;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* Singleton::getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = 0;
    }
    return instance;
}

void setRandomValue(struct Singleton* s) {
    s->value = rand() % 100;
}

void printValue(struct Singleton* s) {
    printf("Value: %d\n", s->value);
}

int main() {
    srand(time(NULL));
    struct Singleton* s = Singleton::getInstance();
    setRandomValue(s);
    printValue(s);
    return 0;
}