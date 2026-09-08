#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SingletonClassName Singleton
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
};

Singleton* Singleton::instance = nullptr;

// Strategy Pattern
typedef void (*StrategyFunction)();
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

// Context
class Context {
    private:
        Strategy* strategy;
    public:
        Context(Strategy* strategy) : strategy(strategy) {}
        void setStrategy(Strategy* strategy) {
            this->strategy = strategy;
        }
        void executeStrategy() {
            strategy->execute();
        }
};

int main() {
    srand(time(0));
    int choice = rand() % 2 + 1;

    Strategy* strategy = nullptr;
    if (choice == 1) {
        strategy = new ConcreteStrategyA();
    } else {
        strategy = new ConcreteStrategyB();
    }

    Context context(strategy);
    context.executeStrategy();

    delete strategy;
    return 0;
}