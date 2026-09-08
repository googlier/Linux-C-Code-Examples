#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    struct Observer *next;
    void (*update)(int value);
} Observer;

typedef struct Subject {
    int value;
    Observer *observers;
} Subject;

void subject_add_observer(Subject *subject, Observer *observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void subject_notify(Subject *subject, int value) {
    subject->value = value;
    Observer *observer = subject->observers;
    while (observer != NULL) {
        observer->update(value);
        observer = observer->next;
    }
}

void observer_update(int value) {
    printf("Observer received value: %d\n", value);
}

int main() {
    srand(time(NULL));
    Subject subject = {0, NULL};
    Observer observer = {NULL, observer_update};
    subject_add_observer(&subject, &observer);

    for (int i = 0; i < 5; i++) {
        int random_value = rand() % 100;
        subject_notify(&subject, random_value);
    }

    return 0;
}