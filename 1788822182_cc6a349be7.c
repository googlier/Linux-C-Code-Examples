#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    static struct Singleton* instance;
    int value;

    Singleton(int val) : value(val) {}
    static struct Singleton* getInstance(int val) {
        if (instance == NULL) {
            instance = new Singleton(val);
        }
        return instance;
    }
};

struct Singleton* Singleton::instance = NULL;

// Observer Design Pattern
struct Observer {
    virtual void update(int value) = 0;
};

struct ConcreteObserver : public Observer {
    void update(int value) override {
        printf("New Value: %d\n", value);
    }
};

// Subject Design Pattern
struct Subject {
    std::list<Observer*> observers;

    void addObserver(Observer* observer) {
        observers.push_back(observer);
    }

    void removeObserver(Observer* observer) {
        observers.remove(observer);
    }

    void notifyObservers(int value) {
        for (Observer* observer : observers) {
            observer->update(value);
        }
    }
};

int main() {
    srand(time(NULL));

    Subject subject;
    ConcreteObserver observer;

    subject.addObserver(&observer);

    for (int i = 0; i < 5; ++i) {
        int newValue = rand() % 100;
        subject.notifyObservers(newValue);
    }

    return 0;
}