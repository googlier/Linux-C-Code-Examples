#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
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
    void display() {
        printf("Singleton Instance\n");
    }
};

// Command Design Pattern
typedef void (*CommandFunc)();
typedef struct {
    CommandFunc func;
} Command;

void executeCommand(Command cmd) {
    cmd.func();
}

// Strategy Design Pattern
typedef void (*StrategyFunc)();
typedef struct {
    StrategyFunc func;
} Strategy;

void applyStrategy(Strategy strat) {
    strat.func();
}

// Observer Design Pattern
typedef void (*ObserverFunc)();
typedef struct {
    ObserverFunc func;
} Observer;

void notifyObservers(Observer* observers, int count) {
    for (int i = 0; i < count; i++) {
        observers[i].func();
    }
}

int main() {
    srand(time(0));

    // Singleton Pattern
    INSTANCE->display();

    // Command Pattern
    Command cmd = { INSTANCE->display };
    executeCommand(cmd);

    // Strategy Pattern
    Strategy strat = { INSTANCE->display };
    applyStrategy(strat);

    // Observer Pattern
    Observer observers[2] = { { INSTANCE->display }, { INSTANCE->display } };
    notifyObservers(observers, 2);

    return 0;
}