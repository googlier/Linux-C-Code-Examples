#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define SINGLETON_INSTANCE static Singleton* instance = NULL

class Singleton {
private:
    static Singleton* instance;
    Singleton() {}
public:
    static Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }
};

Singleton* Singleton::instance = NULL;

// Strategy design pattern
typedef void (*Strategy)();

void strategyA() {
    printf("Executing strategy A\n");
}

void strategyB() {
    printf("Executing strategy B\n");
}

Strategy strategies[] = {strategyA, strategyB};

int main() {
    srand(time(NULL));
    int randomStrategyIndex = rand() % 2;
    Strategy selectedStrategy = strategies[randomStrategyIndex];
    selectedStrategy();
    return 0;
}