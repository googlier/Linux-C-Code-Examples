#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    struct Observer *next;
    void (*update)(int);
} Observer;

void register_observer(Observer **head, Observer *new_observer) {
    new_observer->next = *head;
    *head = new_observer;
}

void notify_observers(Observer *head, int value) {
    while (head) {
        head->update(value);
        head = head->next;
    }
}

// Subject
typedef struct Subject {
    Observer *observers;
    int state;
} Subject;

void attach(Subject *subject, Observer *observer) {
    register_observer(&subject->observers, observer);
}

void detach(Subject *subject, Observer *observer) {
    Observer *current = subject->observers;
    Observer *prev = NULL;
    while (current) {
        if (current == observer) {
            if (prev) {
                prev->next = current->next;
            } else {
                subject->observers = current->next;
            }
            free(current);
            return;
        }
        prev = current;
        current = current->next;
    }
}

void set_state(Subject *subject, int state) {
    subject->state = state;
    notify_observers(subject->observers, state);
}

// Concrete Observer
void display_state(int state) {
    printf("Current state: %d\n", state);
}

int main() {
    srand(time(NULL));
    Subject subject = {NULL, 0};
    Observer observer1 = {NULL, display_state};
    Observer observer2 = {NULL, display_state};

    attach(&subject, &observer1);
    attach(&subject, &observer2);

    set_state(&subject, rand() % 100);
    set_state(&subject, rand() % 100);

    detach(&subject, &observer1);

    set_state(&subject, rand() % 100);

    return 0;
}