#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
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

int main() {
    srand(time(0));
    int randomValue = rand() % 100;
    struct Singleton* singleton = Singleton::getInstance(randomValue);
    printf("Singleton Value: %d\n", singleton->value);
    return 0;
}