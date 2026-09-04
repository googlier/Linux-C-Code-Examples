#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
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
};

// Observer Pattern
class Observer {
public:
    virtual void update(int data) = 0;
};

class Subject {
private:
    int data;
    Observer* observer;

public:
    void addObserver(Observer* o) {
        observer = o;
    }

    void setData(int d) {
        data = d;
        notify();
    }

    void notify() {
        if (observer) {
            observer->update(data);
        }
    }
};

class ConcreteObserver : public Observer {
public:
    void update(int data) override {
        printf("Received data: %d\n", data);
    }
};

// Strategy Pattern
typedef void (*Strategy)(int);

void strategyA(int data) {
    printf("Strategy A: %d\n", data);
}

void strategyB(int data) {
    printf("Strategy B: %d\n", data);
}

void executeStrategy(Strategy strategy, int data) {
    strategy(data);
}

int main() {
    srand(time(NULL));

    // Singleton Pattern
    Singleton* singleton = INSTANCE;
    printf("Singleton instance address: %p\n", singleton);

    // Observer Pattern
    Subject subject;
    ConcreteObserver observer;
    subject.addObserver(&observer);
    subject.setData(rand() % 100);

    // Strategy Pattern
    Strategy strategies[2] = {strategyA, strategyB};
    int randomStrategy = rand() % 2;
    executeStrategy(strategies[randomStrategy], rand() % 100);

    return 0;
}