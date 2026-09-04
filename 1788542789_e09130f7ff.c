#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
    Singleton() : data(rand()) {}
};

struct Singleton* Singleton::instance = nullptr;

struct Singleton* getInstance() {
    if (Singleton::instance == nullptr) {
        Singleton::instance = new Singleton();
    }
    return Singleton::instance;
}

// Observer Pattern
struct Observer {
    virtual void update(int data) = 0;
};

struct ConcreteObserver : public Observer {
    void update(int data) override {
        printf("Observer received data: %d\n", data);
    }
};

struct Subject {
    struct Observer* observer;
    void attach(Observer* o) {
        observer = o;
    }
    void notify() {
        if (observer != nullptr) {
            observer->update(getInstance()->data);
        }
    }
};

int main() {
    srand(time(0));
    Subject subject;
    ConcreteObserver observer;
    subject.attach(&observer);

    // Simulate data change
    getInstance()->data = rand();
    subject.notify();

    return 0;
}