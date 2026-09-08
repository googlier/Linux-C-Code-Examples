#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Observer Design Pattern
typedef void (*ObserverFunc)(int);

struct Observer {
    ObserverFunc func;
    struct Observer* next;
};

struct Subject {
    int state;
    struct Observer* observers;
};

void attach(struct Subject* subject, ObserverFunc func) {
    struct Observer* observer = (struct Observer*)malloc(sizeof(struct Observer));
    observer->func = func;
    observer->next = subject->observers;
    subject->observers = observer;
}

void notify(struct Subject* subject) {
    struct Observer* observer = subject->observers;
    while (observer != NULL) {
        observer->func(subject->state);
        observer = observer->next;
    }
}

void stateChanged(struct Subject* subject, int newState) {
    subject->state = newState;
    notify(subject);
}

void observer1(int state) {
    printf("Observer 1 received state: %d\n", state);
}

void observer2(int state) {
    printf("Observer 2 received state: %d\n", state);
}

int main() {
    srand(time(NULL));

    struct Subject subject;
    subject.observers = NULL;

    attach(&subject, observer1);
    attach(&subject, observer2);

    for (int i = 0; i < 5; i++) {
        int newState = rand() % 100;
        stateChanged(&subject, newState);
        sleep(1);
    }

    return 0;
}