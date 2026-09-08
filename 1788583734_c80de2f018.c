#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int value;
    static struct Singleton* instance;

    static struct Singleton* getInstance(int value) {
        if (instance == NULL) {
            instance = (struct Singleton*)malloc(sizeof(struct Singleton));
            instance->value = value;
        }
        return instance;
    }

    void setValue(int value) {
        instance->value = value;
    }

    int getValue() {
        return instance->value;
    }
};

struct Singleton* Singleton::instance = NULL;

// Observer Design Pattern
struct Observer {
    virtual void update(int value) = 0;
};

struct ConcreteObserver : Observer {
    void update(int value) {
        printf("Observer: Received value %d\n", value);
    }
};

struct Subject {
    struct Observer* observer;
    int value;

    void attach(struct Observer* observer) {
        this->observer = observer;
    }

    void setValue(int value) {
        this->value = value;
        if (observer != NULL) {
            observer->update(value);
        }
    }
};

int main() {
    srand(time(NULL));

    int initialValue = rand() % 100;
    struct Singleton* singleton = Singleton::getInstance(initialValue);
    printf("Singleton Value: %d\n", singleton->getValue());

    struct ConcreteObserver observer;
    struct Subject subject;
    subject.attach(&observer);

    for (int i = 0; i < 5; i++) {
        int newValue = rand() % 100;
        singleton->setValue(newValue);
        subject.setValue(newValue);
    }

    return 0;
}