#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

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

// Factory Design Pattern
typedef struct {
    void (*create)(void);
} Factory;

void createInt() {
    printf("Int created\n");
}

void createString() {
    printf("String created\n");
}

Factory factoryArray[2] = {createInt, createString};

// Strategy Design Pattern
typedef void (*Strategy)(int);

void strategy1(int x) {
    printf("Strategy 1: %d\n", x * x);
}

void strategy2(int x) {
    printf("Strategy 2: %d\n", x + 10);
}

Strategy strategies[2] = {strategy1, strategy2};

int main() {
    srand(time(NULL));

    struct Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Factory* factory = factoryArray[rand() % 2];
    factory->create();

    Strategy* strategy = strategies[rand() % 2];
    strategy(rand() % 20);

    return 0;
}