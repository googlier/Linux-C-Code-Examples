#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE Singleton* instance = nullptr

class Singleton {
private:
    static INSTANCE;
    Singleton() {}
public:
    static Singleton* getInstance() {
        if (instance == nullptr) {
            instance = new Singleton();
        }
        return instance;
    }
    void showMessage() {
        printf("Hello from Singleton\n");
    }
};
INSTANCE = nullptr;

// Strategy Design Pattern
typedef void (*Strategy)();

class Context {
private:
    Strategy strategy;
public:
    void setStrategy(Strategy s) {
        strategy = s;
    }
    void executeStrategy() {
        if (strategy) strategy();
    }
};

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

int main() {
    srand(time(0));
    int choice = rand() % 2;

    Context context;
    if (choice == 0) context.setStrategy(strategyA);
    else context.setStrategy(strategyB);

    Singleton* singleton = Singleton::getInstance();
    singleton->showMessage();

    context.executeStrategy();

    return 0;
}