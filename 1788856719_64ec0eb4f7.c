#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer pattern
typedef struct Observer {
    void (*update)(void*);
    void* data;
} Observer;

typedef struct Subject {
    Observer** observers;
    int count;
} Subject;

void subject_add_observer(Subject* subject, Observer* observer) {
    subject->observers = realloc(subject->observers, (subject->count + 1) * sizeof(Observer));
    subject->observers[subject->count++] = observer;
}

void subject_notify(Subject* subject) {
    for (int i = 0; i < subject->count; i++) {
        subject->observers[i]->update(subject->observers[i]->data);
    }
}

// Concrete subject
typedef struct ConcreteSubject {
    Subject subject;
    int state;
} ConcreteSubject;

void concrete_subject_set_state(ConcreteSubject* subject, int state) {
    subject->state = state;
    subject_notify(&subject->subject);
}

// Concrete observer
typedef struct ConcreteObserver {
    Observer observer;
    void (*display_state)(int);
} ConcreteObserver;

void concrete_observer_update(void* data) {
    ConcreteObserver* observer = (ConcreteObserver*)data;
    observer->display_state(((ConcreteObserver*)data)->observer.data);
}

int main() {
    srand(time(NULL));

    ConcreteSubject subject = { .subject = { .observers = NULL, .count = 0 } };

    ConcreteObserver observers[5];
    for (int i = 0; i < 5; i++) {
        observers[i].observer.update = concrete_observer_update;
        observers[i].observer.data = &observers[i];
        observers[i].display_state = (void (*)(int))malloc(sizeof(void (*)(int)));
        *observers[i].display_state = (void (*)(int))printf;
        subject_add_observer(&subject.subject, &observers[i].observer);
    }

    for (int i = 0; i < 10; i++) {
        concrete_subject_set_state(&subject, rand() % 100);
        sleep(1);
    }

    for (int i = 0; i < 5; i++) {
        free(observers[i].display_state);
    }

    free(subject.subject.observers);

    return 0;
}