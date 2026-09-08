#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define INSTANCE Singleton::getInstance()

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
    void printMessage() {
        printf("Hello from Singleton!\n");
    }
};

// Strategy design pattern
typedef void (*Strategy)(int);

void strategyA(int num) {
    printf("Strategy A: %d * 2 = %d\n", num, num * 2);
}

void strategyB(int num) {
    printf("Strategy B: %d + 5 = %d\n", num, num + 5);
}

// Factory design pattern
typedef Strategy (*StrategyFactory)(void);

StrategyFactory getStrategy(char* strategyType) {
    if (strcmp(strategyType, "A") == 0) {
        return strategyA;
    } else if (strcmp(strategyType, "B") == 0) {
        return strategyB;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    INSTANCE->printMessage();

    char strategyType = 'A' + rand() % 2;
    Strategy strategy = getStrategy(&strategyType);
    int num = rand() % 100;

    strategy(num);

    return 0;
}