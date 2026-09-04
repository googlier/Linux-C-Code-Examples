#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Observer Pattern
typedef struct Observer {
    int *data;
    struct Observer *next;
} Observer;

typedef struct Subject {
    int *data;
    Observer *observers;
} Subject;

void add_observer(Subject *subject, Observer *observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void notify_observers(Subject *subject) {
    Observer *current = subject->observers;
    while (current != NULL) {
        current->data = subject->data;
        current = current->next;
    }
}

void set_data(Subject *subject, int value) {
    subject->data = value;
    notify_observers(subject);
}

int main() {
    srand(time(0));
    Subject subject = {0, NULL};
    Observer observers[SIZE];

    for (int i = 0; i < SIZE; i++) {
        observers[i].data = NULL;
        add_observer(&subject, &observers[i]);
    }

    for (int i = 0; i < 10; i++) {
        set_data(&subject, rand() % 100);
        printf("Data: %d\n", subject.data);
    }

    return 0;
}