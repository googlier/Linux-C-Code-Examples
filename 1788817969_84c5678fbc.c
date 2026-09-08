#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getSingleton() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef void (*Strategy)(int);

void strategyA(int x) {
    printf("Strategy A: %d\n", x * 2);
}

void strategyB(int x) {
    printf("Strategy B: %d\n", x + 10);
}

void executeStrategy(Strategy s, int x) {
    s(x);
}

int main() {
    srand(time(0));

    struct Singleton* singleton = getSingleton();
    printf("Singleton Data: %d\n", singleton->data);

    Strategy strategies[2] = {strategyA, strategyB};
    int choice = rand() % 2;
    executeStrategy(strategies[choice], singleton->data);

    free(singleton);
    return 0;
}