#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.data = rand() % 100;
    }
    return instance.instance;
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(struct Observer*, int);
    struct Observer* next;
} Observer;

typedef struct Subject {
    int value;
    Observer* observers;
} Subject;

void addObserver(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void notifyObservers(Subject* subject) {
    Observer* observer = subject->observers;
    while (observer) {
        observer->update(observer, subject->value);
        observer = observer->next;
    }
}

void observerUpdate(Observer* observer, int value) {
    printf("Observer received value: %d\n", value);
}

int main() {
    srand(time(0));

    Subject subject = {0, NULL};
    Observer observer = {observerUpdate, NULL};

    addObserver(&subject, &observer);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        subject.value = rand() % 100;
        notifyObservers(&subject);
    }

    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    return 0;
}