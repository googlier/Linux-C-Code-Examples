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

// Strategy Design Pattern
typedef void (*Strategy)(int);

void strategy1(int x) {
    printf("Strategy 1: %d * 2 = %d\n", x, x * 2);
}

void strategy2(int x) {
    printf("Strategy 2: %d + 10 = %d\n", x, x + 10);
}

void executeStrategy(Strategy s, int x) {
    s(x);
}

int main() {
    srand(time(NULL));
    struct Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Strategy strategies[] = {strategy1, strategy2};
    int choice = rand() % 2;
    executeStrategy(strategies[choice], singleton->value);

    return 0;
}