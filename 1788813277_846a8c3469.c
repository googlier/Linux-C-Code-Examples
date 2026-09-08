#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer {
    int id;
    struct Observer* next;
    void (*update)(int);
} Observer;

typedef struct Subject {
    int state;
    Observer* observers;
} Subject;

void attach(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void notify(Subject* subject) {
    Observer* observer = subject->observers;
    while (observer != NULL) {
        observer->update(subject->state);
        observer = observer->next;
    }
}

void updateObserver(int data) {
    printf("Observer received data: %d\n", data);
}

int main() {
    srand(time(0));
    Subject subject;
    subject.state = 0;
    subject.observers = NULL;

    Observer observer1 = {1, NULL, updateObserver};
    Observer observer2 = {2, NULL, updateObserver};

    attach(&subject, &observer1);
    attach(&subject, &observer2);

    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    subject.state = 42;
    notify(&subject);

    return 0;
}