#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Interface
typedef struct Observer {
    void (*update)(struct Observer *, int);
    struct Observer *next;
} Observer;

// Subject Class
typedef struct Subject {
    int state;
    Observer *head;
} Subject;

// Concrete Observer
typedef struct ConcreteObserver {
    int id;
    struct Observer base;
} ConcreteObserver;

// Method to update observers
void update_observer(Observer *observer, int state) {
    ConcreteObserver *concrete = (ConcreteObserver *)observer;
    printf("Observer %d received state: %d\n", concrete->id, state);
}

// Register an observer
void register_observer(Subject *subject, Observer *observer) {
    observer->next = subject->head;
    subject->head = observer;
}

// Unregister an observer
void unregister_observer(Subject *subject, Observer *observer) {
    Observer *current = subject->head;
    Observer *prev = NULL;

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

// Notify all observers
void notify_observers(Subject *subject) {
    Observer *current = subject->head;
    while (current != NULL) {
        current->update(current, subject->state);
        current = current->next;
    }
}

int main() {
    srand(time(0));

    // Create subject and observers
    Subject subject;
    subject.head = NULL;
    subject.state = 0;

    ConcreteObserver observers[5];
    for (int i = 0; i < 5; i++) {
        observers[i].id = i + 1;
        observers[i].base.update = update_observer;
    }

    // Register observers
    for (int i = 0; i < 5; i++) {
        register_observer(&subject, (Observer *)&observers[i]);
    }

    // Change state and notify observers
    for (int i = 0; i < 5; i++) {
        subject.state = rand() % 100;
        notify_observers(&subject);
        sleep(1);
    }

    // Unregister observers
    for (int i = 0; i < 5; i++) {
        unregister_observer(&subject, (Observer *)&observers[i]);
    }

    return 0;
}