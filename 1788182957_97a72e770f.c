#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE static Singleton* instance = NULL

class Singleton {
public:
    static Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }
    void showMessage() {
        printf("Hello from Singleton!\n");
    }
private:
    Singleton() {}
};

// Observer Design Pattern
class Observer {
public:
    virtual void update(int message) = 0;
};

class Subject {
public:
    void attach(Observer* observer) {
        observers.push_back(observer);
    }
    void detach(Observer* observer) {
        observers.remove(observer);
    }
    void notify(int message) {
        for (auto observer : observers) {
            observer->update(message);
        }
    }
private:
    std::list<Observer*> observers;
};

class ConcreteObserver : public Observer {
public:
    void update(int message) override {
        printf("Observer received message: %d\n", message);
    }
};

int main() {
    srand(time(0));
    Singleton* singleton = Singleton::getInstance();
    singleton->showMessage();

    Subject* subject = new Subject();
    Observer* observer1 = new ConcreteObserver();
    Observer* observer2 = new ConcreteObserver();

    subject->attach(observer1);
    subject->attach(observer2);

    int randomMessage = rand() % 100;
    subject->notify(randomMessage);

    subject->detach(observer1);
    subject->notify(randomMessage);

    delete observer1;
    delete observer2;
    delete subject;

    return 0;
}