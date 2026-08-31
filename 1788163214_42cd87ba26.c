#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE Singleton* getInstance()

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
Singleton* Singleton::instance = nullptr;

// Strategy Design Pattern
typedef void (*Strategy)();

void strategyA() {
    printf("Strategy A\n");
}

void strategyB() {
    printf("Strategy B\n");
}

void executeStrategy(Strategy strategy) {
    strategy();
}

int main() {
    srand(time(0));
    int choice = rand() % 2 + 1;
    Strategy strategy = choice == 1 ? strategyA : strategyB;
    executeStrategy(strategy);

    Singleton* singleton = Singleton::getInstance();
    singleton->operation();

    return 0;
}