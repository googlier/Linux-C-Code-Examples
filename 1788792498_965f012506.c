#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Observer Pattern
struct Observer {
    void (*update)(int value);
};

struct Subject {
    int value;
    struct Observer* observers[SIZE];
    int observer_count;
};

void addObserver(struct Subject* subject, struct Observer* observer) {
    subject->observers[subject->observer_count++] = observer;
}

void notifyObservers(struct Subject* subject) {
    for (int i = 0; i < subject->observer_count; i++) {
        subject->observers[i]->update(subject->value);
    }
}

void updateDisplay(int value) {
    printf("Display: %d\n", value);
}

void updateLogger(int value) {
    printf("Logger: %d\n", value);
}

// Singleton Pattern
struct Singleton {
    static struct Singleton* instance;
    int data;
    struct Singleton() {
        data = rand() % 100;
    }
};

struct Singleton* Singleton::instance = nullptr;

struct Singleton* getInstance() {
    if (Singleton::instance == nullptr) {
        Singleton::instance = new Singleton();
    }
    return Singleton::instance;
}

int main() {
    srand(time(NULL));

    struct Subject subject;
    struct Observer displayObserver = {updateDisplay};
    struct Observer loggerObserver = {updateLogger};

    addObserver(&subject, &displayObserver);
    addObserver(&subject, &loggerObserver);

    subject.value = rand() % 100;
    notifyObservers(&subject);

    struct Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    return 0;
}