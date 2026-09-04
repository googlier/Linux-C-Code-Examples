#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    static Singleton* instance;
    int data;

    Singleton(int val) : data(val) {}
    static Singleton* getInstance(int val) {
        if (instance == NULL) {
            instance = new Singleton(val);
        }
        return instance;
    }
};

Singleton* Singleton::instance = NULL;

// Observer Design Pattern
struct Observer {
    virtual void update(int value) = 0;
};

struct Subject {
    int state;
    Observer* observers[10];
    int observerCount;

    Subject() : state(0), observerCount(0) {}

    void addObserver(Observer* observer) {
        observers[observerCount++] = observer;
    }

    void setState(int newState) {
        state = newState;
        notifyObservers();
    }

    void notifyObservers() {
        for (int i = 0; i < observerCount; i++) {
            observers[i]->update(state);
        }
    }
};

struct ConcreteObserver : Observer {
    void update(int value) override {
        printf("Observer received update: %d\n", value);
    }
};

int main() {
    srand(time(NULL));

    Singleton* singleton = Singleton::getInstance(rand() % 100);

    Subject subject;
    ConcreteObserver observer;

    subject.addObserver(&observer);

    subject.setState(rand() % 100);

    return 0;
}