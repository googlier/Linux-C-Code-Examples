#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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
};

Singleton* Singleton::instance = nullptr;

// Observer Pattern
class Observer {
public:
    virtual void update(int value) = 0;
};

class Subject {
private:
    int state;
    Observer* observer;
public:
    void setState(int state) {
        this->state = state;
        notifyObserver();
    }
    void attach(Observer* observer) {
        this->observer = observer;
    }
    void notifyObserver() {
        if (observer != nullptr) {
            observer->update(state);
        }
    }
};

class ConcreteObserver : public Observer {
public:
    void update(int value) override {
        printf("Observer: State updated to %d\n", value);
    }
};

int main() {
    srand(time(0));
    int randomValue = rand() % 100;
    Subject subject;
    ConcreteObserver observer;
    subject.attach(&observer);
    subject.setState(randomValue);
    return 0;
}