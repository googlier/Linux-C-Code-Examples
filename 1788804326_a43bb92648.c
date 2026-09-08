#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
    struct Singleton() : data(rand()) {}
    static struct Singleton* getInstance() {
        if (instance == NULL) {
            instance = new struct Singleton();
        }
        return instance;
    }
};

struct Singleton* Singleton::instance = NULL;

// Strategy design pattern
typedef void (*Strategy)(int);

void StrategyA(int data) {
    printf("Strategy A: %d\n", data);
}

void StrategyB(int data) {
    printf("Strategy B: %d\n", data);
}

int main() {
    srand(time(0));

    // Singleton usage
    struct Singleton* singletonInstance = Singleton::getInstance();
    printf("Singleton data: %d\n", singletonInstance->data);

    // Strategy usage
    Strategy strategy = rand() % 2 ? StrategyA : StrategyB;
    strategy(singletonInstance->data);

    return 0;
}