#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer *next;
} Observer;

typedef struct Subject {
    int data;
    Observer *observers;
    void (*add_observer)(struct Subject*, Observer*);
    void (*remove_observer)(struct Subject*, Observer*);
    void (*notify_observers)(struct Subject*);
} Subject;

void subject_add_observer(Subject *subject, Observer *observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void subject_remove_observer(Subject *subject, Observer *observer) {
    Observer *current = subject->observers;
    Observer *previous = NULL;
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

void subject_notify_observers(Subject *subject) {
    Observer *current = subject->observers;
    while (current != NULL) {
        current->update(subject->data);
        current = current->next;
    }
}

void observer_update(int data) {
    printf("Data updated to: %d\n", data);
}

int main() {
    srand(time(NULL));
    Subject subject = {0, NULL, subject_add_observer, subject_remove_observer, subject_notify_observers};
    Observer observer1 = {observer_update, NULL};
    Observer observer2 = {observer_update, NULL};

    subject.add_observer(&subject, &observer1);
    subject.add_observer(&subject, &observer2);

    for (int i = 0; i < 5; i++) {
        subject.data = rand() % 100;
        subject.notify_observers();
        sleep(1);
    }

    subject.remove_observer(&subject, &observer1);
    subject.data = rand() % 100;
    subject.notify_observers();

    return 0;
}