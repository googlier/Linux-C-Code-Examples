#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE (Singleton::getInstance())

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
    void showMessage() {
        printf("Singleton instance created\n");
    }
};

// Observer Design Pattern
struct Observer {
    virtual void update(int value) = 0;
};

struct Subject {
    void attach(Observer* observer) {
        observers.push_back(observer);
    }
    void detach(Observer* observer) {
        observers.erase(std::remove(observers.begin(), observers.end(), observer), observers.end());
    }
    void notify(int value) {
        for (Observer* observer : observers) {
            observer->update(value);
        }
    }
private:
    std::vector<Observer*> observers;
};

class ConcreteObserver : public Observer {
public:
    void update(int value) override {
        printf("Observed value: %d\n", value);
    }
};

int main() {
    srand(time(NULL));
    INSTANCE.showMessage();
    Subject subject;
    ConcreteObserver observer;
    subject.attach(&observer);
    subject.notify(rand() % 100);
    return 0;
}