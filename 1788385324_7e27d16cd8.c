#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = value;
        instance->instance = instance;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer* next;
} Observer;

void notifyObservers(Observer* observers, int value) {
    Observer* current = observers;
    while (current != NULL) {
        current->update(value);
        current = current->next;
    }
}

// Subject Design Pattern
typedef struct Subject {
    int state;
    Observer* observers;
} Subject;

void attach(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void detach(Subject* subject, Observer* observer) {
    Observer* current = subject->observers;
    Observer* prev = NULL;
    while (current != NULL) {
        if (current == observer) {
            if (prev == NULL) {
                subject->observers = current->next;
            } else {
                prev->next = current->next;
            }
            break;
        }
        prev = current;
        current = current->next;
    }
}

void setState(Subject* subject, int state) {
    subject->state = state;
    notifyObservers(subject->observers, state);
}

// Observer Implementation
void observerUpdate(int value) {
    printf("Observer received: %d\n", value);
}

int main() {
    srand(time(NULL));
    Subject* subject = (Subject*)malloc(sizeof(Subject));
    subject->observers = NULL;

    Observer* observer1 = (Observer*)malloc(sizeof(Observer));
    observer1->update = observerUpdate;
    attach(subject, observer1);

    Observer* observer2 = (Observer*)malloc(sizeof(Observer));
    observer2->update = observerUpdate;
    attach(subject, observer2);

    for (int i = 0; i < 5; i++) {
        setState(subject, rand() % 100);
    }

    detach(subject, observer1);
    detach(subject, observer2);

    free(subject);
    free(observer1);
    free(observer2);

    return 0;
}