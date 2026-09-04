#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE static Singleton* instance = NULL

class Singleton {
private:
    Singleton() {}
    ~Singleton() {}

public:
    static Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }

    void doSomething() {
        printf("Singleton instance is doing something.\n");
    }
};

// Strategy Design Pattern
typedef void (*Strategy)(int);

class Context {
private:
    Strategy strategy;

public:
    Context(Strategy s) : strategy(s) {}

    void setStrategy(Strategy s) {
        strategy = s;
    }

    void executeStrategy(int data) {
        strategy(data);
    }
};

void strategyA(int data) {
    printf("Executing strategy A with data: %d\n", data);
}

void strategyB(int data) {
    printf("Executing strategy B with data: %d\n", data);
}

// Command Design Pattern
typedef void (*Command)(void*);

class CommandInvoker {
private:
    Command command;
    void* data;

public:
    CommandInvoker(Command c, void* d) : command(c), data(d) {}

    void execute() {
        command(data);
    }
};

void commandAction(void* data) {
    printf("Command action performed with data: %d\n", *(int*)data);
}

int main() {
    srand(time(NULL));

    // Singleton Pattern
    Singleton* singleton = Singleton::getInstance();
    singleton->doSomething();

    // Strategy Pattern
    Context context(strategyA);
    context.executeStrategy(rand() % 100);

    context.setStrategy(strategyB);
    context.executeStrategy(rand() % 100);

    // Command Pattern
    int data = rand() % 100;
    CommandInvoker invoker(commandAction, &data);
    invoker.execute();

    return 0;
}