#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define INSTANCE Singleton::getInstance()

class Singleton {
private:
    static Singleton* instance;
    Singleton() {}
public:
    static Singleton* getInstance() {
        if (instance == nullptr) {
            instance = new Singleton();
        }
        return instance;
    }
    void operation() {
        printf("Singleton operation\n");
    }
};

// Strategy Pattern
typedef void (*Strategy)();

void strategyA() {
    printf("Strategy A\n");
}

void strategyB() {
    printf("Strategy B\n");
}

Strategy strategies[] = {strategyA, strategyB};

// Context Pattern
typedef void (*ContextOperation)();

void contextOperation() {
    int choice = rand() % 2;
    strategies[choice]();
}

int main() {
    srand(time(NULL));

    INSTANCE->operation();

    contextOperation();

    return 0;
}