#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Observer Pattern
typedef struct Observer {
    int *data;
    struct Observer *next;
} Observer;

typedef struct Subject {
    int value;
    Observer *observers;
} Subject;

void subject_attach(Subject *subject, Observer *observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void subject_detach(Subject *subject, Observer *observer) {
    Observer *current = subject->observers;
    Observer *previous = NULL;

    if (current == observer) {
        subject->observers = current->next;
        free(current);
        return;
    }

    while (current != NULL && current != observer) {
        previous = current;
        current = current->next;
    }

    if (current == observer) {
        previous->next = current->next;
        free(current);
    }
}

void subject_notify(Subject *subject) {
    Observer *observer = subject->observers;
    while (observer != NULL) {
        observer->data = &(subject->value);
        observer = observer->next;
    }
}

void update_observer(Observer *observer) {
    printf("Observer value: %d\n", *observer->data);
}

int main() {
    srand(time(0));

    Subject subject;
    subject.value = 0;

    Observer observers[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        observers[i].data = (int *)malloc(sizeof(int));
        *observers[i].data = 0;
        subject_attach(&subject, &observers[i]);
    }

    for (int i = 0; i < 10; i++) {
        subject.value = rand() % 100;
        subject_notify(&subject);
        for (int j = 0; j < ARRAY_SIZE; j++) {
            update_observer(&observers[j]);
        }
    }

    for (int i = 0; i < ARRAY_SIZE; i++) {
        subject_detach(&subject, &observers[i]);
        free(observers[i].data);
    }

    return 0;
}