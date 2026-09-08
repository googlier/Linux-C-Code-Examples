#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

// Observer Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer *next;
} Observer;

typedef struct Subject {
    int data;
    Observer *observers;
    void (*addObserver)(struct Subject *, Observer *);
    void (*removeObserver)(struct Subject *, Observer *);
    void (*notifyObservers)(struct Subject *);
} Subject;

void add_observer(Subject *s, Observer *o) {
    o->next = s->observers;
    s->observers = o;
}

void remove_observer(Subject *s, Observer *o) {
    Observer *current = s->observers;
    Observer *prev = NULL;
    while (current != NULL) {
        if (current == o) {
            if (prev == NULL) {
                s->observers = current->next;
            } else {
                prev->next = current->next;
            }
            break;
        }
        prev = current;
        current = current->next;
    }
}

void notify_observers(Subject *s) {
    Observer *current = s->observers;
    while (current != NULL) {
        current->update(s->data);
        current = current->next;
    }
}

void subject_set_data(Subject *s, int data) {
    s->data = data;
    notify_observers(s);
}

// Problem: Implement a simple observer pattern to track changes in a subject's data

int main() {
    srand(time(NULL));

    Subject subject;
    subject.data = 0;
    subject.observers = NULL;
    subject.addObserver = add_observer;
    subject.removeObserver = remove_observer;
    subject.notifyObservers = notify_observers;

    Observer observers[MAX_SIZE];
    for (int i = 0; i < MAX_SIZE; i++) {
        observers[i].update = (void (*)(int))printf;
    }

    for (int i = 0; i < 10; i++) {
        subject.addObserver(&subject, &observers[i]);
    }

    for (int i = 0; i < 10; i++) {
        subject_set_data(&subject, rand() % 100);
    }

    for (int i = 0; i < 5; i++) {
        subject.removeObserver(&subject, &observers[i]);
    }

    for (int i = 0; i < 5; i++) {
        subject_set_data(&subject, rand() % 100);
    }

    return 0;
}