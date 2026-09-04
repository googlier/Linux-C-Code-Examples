#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Observer Design Pattern
typedef struct Observer {
    int (*update)(struct Observer*, int);
    struct Observer* next;
} Observer;

void notifyObservers(Observer* observer, int newValue) {
    while (observer != NULL) {
        observer->update(observer, newValue);
        observer = observer->next;
    }
}

// Subject Design Pattern
typedef struct {
    int value;
    Observer* observers;
} Subject;

void attach(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void detach(Subject* subject, Observer* observer) {
    Observer* current = subject->observers;
    Observer* previous = NULL;

    while (current != NULL) {
        if (current == observer) {
            if (previous == NULL) {
                subject->observers = current->next;
            } else {
                previous->next = current->next;
            }
            break;
        }
        previous = current;
        current = current->next;
    }
}

void setValue(Subject* subject, int newValue) {
    subject->value = newValue;
    notifyObservers(subject->observers, newValue);
}

// Main Program
int update(Observer* observer, int newValue) {
    printf("Observer updated with new value: %d\n", newValue);
    return 0;
}

int main() {
    srand(time(NULL));

    Subject subject;
    subject.value = 0;
    subject.observers = NULL;

    Observer observer1;
    observer1.update = update;
    observer1.next = NULL;

    Observer observer2;
    observer2.update = update;
    observer2.next = NULL;

    attach(&subject, &observer1);
    attach(&subject, &observer2);

    setValue(&subject, getInstance()->value);

    detach(&subject, &observer1);

    setValue(&subject, getInstance()->value);

    return 0;
}