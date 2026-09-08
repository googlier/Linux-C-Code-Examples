#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = NULL;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer* next;
} Observer;

void notifyObservers(Observer* observers, int data) {
    Observer* current = observers;
    while (current != NULL) {
        current->update(data);
        current = current->next;
    }
}

// Subject Design Pattern
typedef struct Subject {
    int data;
    Observer* observers;
} Subject;

void subscribe(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void unsubscribe(Subject* subject, Observer* observer) {
    Observer* current = subject->observers;
    Observer* prev = NULL;
    while (current != NULL) {
        if (current == observer) {
            if (prev == NULL) {
                subject->observers = current->next;
            } else {
                prev->next = current->next;
            }
            free(observer);
            return;
        }
        prev = current;
        current = current->next;
    }
}

void setData(Subject* subject, int data) {
    subject->data = data;
    notifyObservers(subject->observers, data);
}

int main() {
    srand(time(NULL));
    int randomData = rand() % 100;

    Subject subject = {0, NULL};
    Observer observer1 = {NULL, NULL};
    Observer observer2 = {NULL, NULL};

    observer1.update = (void (*)(int))printf("Observer 1: %d\n", randomData);
    observer2.update = (void (*)(int))printf("Observer 2: %d\n", randomData);

    subscribe(&subject, &observer1);
    subscribe(&subject, &observer2);

    setData(&subject, randomData);

    unsubscribe(&subject, &observer1);

    setData(&subject, randomData);

    return 0;
}