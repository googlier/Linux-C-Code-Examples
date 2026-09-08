#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
    struct Singleton() {
        data = rand() % 100;
    }
    static struct Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }
};

struct Singleton* Singleton::instance = NULL;

// Strategy Design Pattern
typedef void (*Strategy)(int);

void strategyA(int value) {
    printf("Strategy A: %d\n", value);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value * 2);
}

// Factory Design Pattern
struct StrategyFactory {
    static Strategy getStrategy(char type) {
        switch(type) {
            case 'A':
                return strategyA;
            case 'B':
                return strategyB;
            default:
                return NULL;
        }
    }
};

int main() {
    srand(time(NULL));

    struct Singleton* singleton = Singleton::getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    char strategyType = rand() % 2 == 0 ? 'A' : 'B';
    Strategy strategy = StrategyFactory::getStrategy(strategyType);
    if (strategy) {
        strategy(singleton->data);
    } else {
        printf("Invalid strategy type\n");
    }

    return 0;
}