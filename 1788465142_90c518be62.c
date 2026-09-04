#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int);
} Observer;

typedef struct Subject {
    int data;
    Observer* observers[10];
    int observer_count;
} Subject;

void add_observer(Subject* subject, Observer* observer) {
    subject->observers[subject->observer_count++] = observer;
}

void notify_observers(Subject* subject) {
    for (int i = 0; i < subject->observer_count; i++) {
        subject->observers[i]->update(subject->data);
    }
}

void Subject_update(Subject* subject, int new_data) {
    subject->data = new_data;
    notify_observers(subject);
}

// Problem: Implement a simple counter that increments every second
int main() {
    srand(time(NULL));

    Subject subject = {0};
    Observer observer = {0};
    observer.update = (void (*)(int))printf;

    add_observer(&subject, &observer);

    while (1) {
        Subject_update(&subject, subject.data + 1);
        sleep(1);
    }

    return 0;
}