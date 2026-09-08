#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer *next;
} Observer;

void notify_observers(Observer *observers, int value) {
    while (observers != NULL) {
        observers->update(value);
        observers = observers->next;
    }
}

// Subject interface
typedef struct Subject {
    void (*register_observer)(struct Subject *, Observer *);
    void (*unregister_observer)(struct Subject *, Observer *);
    void (*notify)(struct Subject *);
} Subject;

void register_observer(Subject *subject, Observer *observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void unregister_observer(Subject *subject, Observer *observer) {
    Observer *current = subject->observers;
    Observer *prev = NULL;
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

void notify(Subject *subject) {
    subject->notify(subject);
}

// Concrete Subject
typedef struct ConcreteSubject {
    Subject subject;
    int state;
    Observer *observers;
} ConcreteSubject;

void concrete_subject_set_state(ConcreteSubject *subject, int state) {
    if (subject->state != state) {
        subject->state = state;
        notify((Subject *)subject);
    }
}

// Concrete Observer
void observer_update(Observer *observer, int value) {
    printf("Observer received value: %d\n", value);
}

int main() {
    srand(time(NULL));
    ConcreteSubject subject;
    subject.subject.register_observer = register_observer;
    subject.subject.unregister_observer = unregister_observer;
    subject.subject.notify = notify;
    subject.state = 0;
    subject.observers = NULL;

    Observer observer1 = {observer_update, NULL};
    Observer observer2 = {observer_update, NULL};

    subject.subject.register_observer(&subject, &observer1);
    subject.subject.register_observer(&subject, &observer2);

    for (int i = 0; i < 5; i++) {
        int new_state = rand() % 100;
        concrete_subject_set_state(&subject, new_state);
        sleep(1);
    }

    subject.subject.unregister_observer(&subject, &observer1);
    subject.subject.unregister_observer(&subject, &observer2);

    return 0;
}