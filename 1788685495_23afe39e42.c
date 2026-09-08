#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define SINGLETON getInstance()

class Singleton {
private:
    static Singleton* instance;

    Singleton() {}
    Singleton(const Singleton&) {}
    Singleton& operator=(const Singleton&) {}

public:
    static Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }

    void showMessage() {
        printf("Singleton Pattern Example\n");
    }
};

Singleton* Singleton::instance = NULL;

// Strategy Pattern
#define STRATEGY getInstance()

class Strategy {
public:
    virtual void execute() = 0;
    virtual ~Strategy() {}
};

class ConcreteStrategyA : public Strategy {
public:
    void execute() override {
        printf("Executing Strategy A\n");
    }
};

class ConcreteStrategyB : public Strategy {
public:
    void execute() override {
        printf("Executing Strategy B\n");
    }
};

class Context {
private:
    Strategy* strategy;

public:
    Context(Strategy* s) : strategy(s) {}

    void setStrategy(Strategy* s) {
        strategy = s;
    }

    void executeStrategy() {
        strategy->execute();
    }
};

Strategy* Strategy::getInstance() {
    srand(time(NULL));
    int choice = rand() % 2;
    if (choice == 0) {
        return new ConcreteStrategyA();
    } else {
        return new ConcreteStrategyB();
    }
}

int main() {
    Singleton::getInstance()->showMessage();

    Context context(STRATEGY);
    context.executeStrategy();

    return 0;
}