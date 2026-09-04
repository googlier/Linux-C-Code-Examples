#include <stdio.h>
#include <stdlib.h>

// Singleton Design Pattern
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
    void showMessage() {
        printf("Singleton instance\n");
    }
};

Singleton* Singleton::instance = nullptr;

// Strategy Design Pattern
class Strategy {
public:
    virtual void execute() = 0;
    virtual ~Strategy() {}
};

class ConcreteStrategyA : public Strategy {
public:
    void execute() override {
        printf("Executing strategy A\n");
    }
};

class ConcreteStrategyB : public Strategy {
public:
    void execute() override {
        printf("Executing strategy B\n");
    }
};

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
    // Create Singleton instance
    Singleton* singleton = Singleton::getInstance();
    singleton->showMessage();

    // Use Strategy pattern
    Context context(new ConcreteStrategyA());
    context.executeStrategy();
    context.setStrategy(new ConcreteStrategyB());
    context.executeStrategy();

    return 0;
}