#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define GET_SINGLETON_INSTANCE(type) \
    ((type*)(((char*)&(type::instance)) - (char*)&((type::instance).instance)))

class Singleton {
public:
    static Singleton* getInstance() {
        static Singleton instance;
        return &instance;
    }
    void showMessage() {
        printf("Singleton Message\n");
    }
private:
    Singleton() {}
    static Singleton instance;
};

Singleton Singleton::instance;

// Strategy Design Pattern
typedef void (*Strategy)();

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

// Context Class
class Context {
public:
    Context(Strategy strategy) : strategy(strategy) {}
    void executeStrategy() {
        strategy();
    }
private:
    Strategy strategy;
};

int main() {
    srand(time(0));
    int choice = rand() % 2 + 1;
    Strategy strategy = (choice == 1) ? strategyA : strategyB;
    Context context(strategy);
    context.executeStrategy();

    Singleton* singletonInstance = GET_SINGLETON_INSTANCE(Singleton);
    singletonInstance->showMessage();

    return 0;
}