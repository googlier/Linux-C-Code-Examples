#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int created = 0;
    if (!created) {
        created = 1;
        instance.data = rand() % 100;
    }
    return &instance;
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer* next;
} Observer;

typedef struct Subject {
    int state;
    Observer* head;
} Subject;

void notifyObservers(Subject* subject) {
    Observer* current = subject->head;
    while (current != NULL) {
        current->update(subject->state);
        current = current->next;
    }
}

void attach(Subject* subject, Observer* observer) {
    observer->next = subject->head;
    subject->head = observer;
}

void detach(Subject* subject, Observer* observer) {
    Observer* current = subject->head;
    Observer* prev = NULL;
    while (current != NULL) {
        if (current == observer) {
            if (prev == NULL) {
                subject->head = current->next;
            } else {
                prev->next = current->next;
            }
            break;
        }
        prev = current;
        current = current->next;
    }
}

void updateObserver(int state) {
    printf("Observer state updated to: %d\n", state);
}

int main() {
    srand(time(0));

    Subject subject;
    subject.state = 0;
    subject.head = NULL;

    Observer observer1;
    Observer observer2;
    observer1.update = updateObserver;
    observer2.update = updateObserver;

    attach(&subject, &observer1);
    attach(&subject, &observer2);

    subject.state = getInstance()->data;
    notifyObservers(&subject);

    detach(&subject, &observer1);
    subject.state = getInstance()->data;
    notifyObservers(&subject);

    return 0;
}