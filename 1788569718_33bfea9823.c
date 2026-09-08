#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
    struct Singleton() {
        data = rand() % 100;
    }
    static struct Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }
};
struct Singleton* Singleton::instance = NULL;

// Observer Design Pattern
struct Observer {
    virtual void update(int data) = 0;
};
struct ConcreteObserver : Observer {
    void update(int data) {
        printf("Data updated: %d\n", data);
    }
};

// Subject Design Pattern
struct Subject {
    ConcreteObserver* observer;
    int data;
    Subject(ConcreteObserver* obs) : observer(obs), data(0) {}
    void setData(int newData) {
        data = newData;
        observer->update(data);
    }
};

int main() {
    srand(time(NULL));
    Subject subject(new ConcreteObserver());
    for (int i = 0; i < ARRAY_SIZE; i++) {
        subject.setData(rand() % 100);
    }
    return 0;
}