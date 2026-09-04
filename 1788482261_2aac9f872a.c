#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct {
    int data[SIZE];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int firstTime = 1;
    if (firstTime) {
        instance.count = 0;
        for (int i = 0; i < SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
        firstTime = 0;
    }
    return &instance;
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(struct Observer*, int);
    struct Observer* next;
} Observer;

typedef struct Subject {
    Observer* observers;
    int value;
} Subject;

void addObserver(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void notifyObservers(Subject* subject) {
    Observer* observer = subject->observers;
    while (observer != NULL) {
        observer->update(observer, subject->value);
        observer = observer->next;
    }
}

void updateValue(Subject* subject, int newValue) {
    subject->value = newValue;
    notifyObservers(subject);
}

void observerUpdate(Observer* observer, int value) {
    printf("Observer received value: %d\n", value);
}

int main() {
    srand(time(0));

    Subject subject;
    subject.observers = NULL;
    subject.value = 0;

    Observer observers[3];
    for (int i = 0; i < 3; i++) {
        observers[i].update = observerUpdate;
        observers[i].next = NULL;
        addObserver(&subject, &observers[i]);
    }

    for (int i = 0; i < 5; i++) {
        updateValue(&subject, rand() % 100);
        sleep(1);
    }

    return 0;
}