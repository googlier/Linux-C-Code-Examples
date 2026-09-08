#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->instance = instance;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(struct Observer*, int);
    struct Observer *next;
} Observer;

void addObserver(Observer** head, Observer* observer) {
    observer->next = *head;
    *head = observer;
}

void notifyObservers(Observer* head, int value) {
    while (head != NULL) {
        head->update(head, value);
        head = head->next;
    }
}

void observerCallback(Observer* observer, int value) {
    printf("Observer: %d\n", value);
}

// Subject Class
typedef struct Subject {
    int state;
    Observer* observers;
} Subject;

void attach(Subject* subject, Observer* observer) {
    addObserver(&subject->observers, observer);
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
            free(observer);
            return;
        }
        prev = current;
        current = current->next;
    }
}

void setState(Subject* subject, int state) {
    subject->state = state;
    notifyObservers(subject->observers, state);
}

// Main Function
int main() {
    srand(time(NULL));
    Subject* subject = (Subject*)malloc(sizeof(Subject));
    subject->state = 0;
    subject->observers = NULL;

    Observer* observer1 = (Observer*)malloc(sizeof(Observer));
    observer1->update = observerCallback;
    observer1->next = NULL;

    Observer* observer2 = (Observer*)malloc(sizeof(Observer));
    observer2->update = observerCallback;
    observer2->next = NULL;

    attach(subject, observer1);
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