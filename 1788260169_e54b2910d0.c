#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* Singleton::getInstance(int data) {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = data;
    }
    return instance;
}

// Strategy Design Pattern
typedef void (*StrategyFunc)(int);

void strategyA(int data) {
    printf("Strategy A: %d\n", data * 2);
}

void strategyB(int data) {
    printf("Strategy B: %d\n", data + 10);
}

int main() {
    srand(time(NULL));
    int data = rand() % 100;

    // Create Singleton instance
    struct Singleton* singleton = Singleton::getInstance(data);

    // Select strategy randomly
    StrategyFunc strategy = (rand() % 2 == 0) ? strategyA : strategyB;

    // Execute strategy
    strategy(singleton->data);

    return 0;
}