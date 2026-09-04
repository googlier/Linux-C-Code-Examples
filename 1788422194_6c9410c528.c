#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
    }
    return instance;
}

// Observer Pattern
typedef struct Observer {
    int id;
    struct Observer* next;
} Observer;

typedef struct Subject {
    int state;
    Observer* observers;
} Subject;

void addObserver(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void notifyObservers(Subject* subject) {
    Observer* observer = subject->observers;
    while (observer != NULL) {
        printf("Observer %d notified, State: %d\n", observer->id, subject->state);
        observer = observer->next;
    }
}

void setState(Subject* subject, int state) {
    subject->state = state;
    notifyObservers(subject);
}

int main() {
    srand(time(0));

    Subject subject = {0, NULL};
    Observer observer1 = {1, NULL};
    Observer observer2 = {2, NULL};

    addObserver(&subject, &observer1);
    addObserver(&subject, &observer2);

    setState(&subject, rand() % 100);

    return 0;
}