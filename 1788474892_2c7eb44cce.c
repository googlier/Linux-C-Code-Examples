#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define SINGLETON_INSTANCE static Singleton *instance = NULL;

class Singleton {
private:
    Singleton() {}
    Singleton(const Singleton&) {}
    Singleton& operator=(const Singleton&) {}
    ~Singleton() {}
public:
    static Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }
};

// Observer Pattern
#define OBSERVER_LIST_SIZE 10
#define OBSERVER_CHANGE 0
#define OBSERVER_UNCHANGE 1

class Observer {
public:
    virtual ~Observer() {}
    virtual void update(int change) = 0;
};

class Subject {
private:
    Observer* observers[OBSERVER_LIST_SIZE];
    int observerCount;
public:
    Subject() : observerCount(0) {}
    void addObserver(Observer* observer) {
        observers[observerCount++] = observer;
    }
    void notifyObservers(int change) {
        for (int i = 0; i < observerCount; i++) {
            observers[i]->update(change);
        }
    }
};

class ConcreteObserver : public Observer {
private:
    int state;
public:
    ConcreteObserver() : state(OBSERVER_UNCHANGE) {}
    void update(int change) {
        if (change == OBSERVER_CHANGE) {
            state = change;
            printf("Observer state changed to %d\n", state);
        }
    }
};

int main() {
    srand(time(NULL));

    Subject* subject = new Subject();
    ConcreteObserver* observer = new ConcreteObserver();

    subject->addObserver(observer);

    int change = rand() % 2;
    subject->notifyObservers(change);

    delete subject;
    delete observer;

    return 0;
}