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
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }
};

Singleton* Singleton::instance = NULL;

// Observer Design Pattern
class Observer {
public:
    virtual void update(int value) = 0;
};

class ConcreteObserver : public Observer {
public:
    void update(int value) {
        printf("Received value: %d\n", value);
    }
};

class Subject {
private:
    Observer* observer;
public:
    void attach(Observer* obs) {
        observer = obs;
    }
    void notify(int value) {
        observer->update(value);
    }
};

int main() {
    srand(time(NULL));
    Subject* subject = new Subject();
    Observer* observer = new ConcreteObserver();
    subject->attach(observer);

    for (int i = 0; i < 5; i++) {
        int value = rand() % 100;
        subject->notify(value);
    }

    delete observer;
    delete subject;
    return 0;
}