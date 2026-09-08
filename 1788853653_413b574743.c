#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(struct Observer *self, int value);
    struct Observer *next;
} Observer;

void observer_update(Observer *self, int value) {
    printf("Observer received value: %d\n", value);
}

Observer *observer_create() {
    Observer *observer = (Observer *)malloc(sizeof(Observer));
    observer->update = observer_update;
    observer->next = NULL;
    return observer;
}

void observer_destroy(Observer *observer) {
    free(observer);
}

void notify_observers(Observer *observer, int value) {
    Observer *current = observer;
    while (current != NULL) {
        current->update(current, value);
        current = current->next;
    }
}

// Subject Pattern
typedef struct Subject {
    Observer *observers;
} Subject;

void subject_add_observer(Subject *self, Observer *observer) {
    observer->next = self->observers;
    self->observers = observer;
}

void subject_remove_observer(Subject *self, Observer *observer) {
    Observer *current = self->observers;
    Observer *previous = NULL;
    while (current != NULL) {
        if (current == observer) {
            if (previous == NULL) {
                self->observers = current->next;
            } else {
                previous->next = current->next;
            }
            observer_destroy(observer);
            break;
        }
        previous = current;
        current = current->next;
    }
}

void subject_notify(Subject *self, int value) {
    notify_observers(self->observers, value);
}

// Random Number Generator
int generate_random_number(int min, int max) {
    return min + rand() % (max - min + 1);
}

int main() {
    srand(time(NULL));

    Subject subject;
    subject.observers = NULL;

    Observer *observer1 = observer_create();
    Observer *observer2 = observer_create();

    subject_add_observer(&subject, observer1);
    subject_add_observer(&subject, observer2);

    int random_number = generate_random_number(1, 100);
    subject_notify(&subject, random_number);

    subject_remove_observer(&subject, observer1);
    subject_remove_observer(&subject, observer2);

    observer_destroy(observer1);
    observer_destroy(observer2);

    return 0;
}