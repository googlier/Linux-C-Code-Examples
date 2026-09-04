#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer* next;
} Observer;

typedef struct Subject {
    int state;
    Observer* observers;
} Subject;

void add_observer(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void remove_observer(Subject* subject, Observer* observer) {
    Observer* current = subject->observers;
    Observer* previous = NULL;

    if (current == observer) {
        subject->observers = current->next;
        return;
    }

    while (current != NULL && current != observer) {
        previous = current;
        current = current->next;
    }

    if (current == observer) {
        previous->next = current->next;
    }
}

void notify_observers(Subject* subject) {
    Observer* current = subject->observers;
    while (current != NULL) {
        current->update(subject->state);
        current = current->next;
    }
}

void update_observer(int state) {
    printf("Observer updated with state: %d\n", state);
}

// Subject implementation
void set_state(Subject* subject, int state) {
    subject->state = state;
    notify_observers(subject);
}

// Main
int main() {
    srand(time(NULL));

    Subject subject = {0, NULL};
    Observer observer = {update_observer, NULL};

    add_observer(&subject, &observer);

    for (int i = 0; i < 5; i++) {
        int new_state = rand() % 100;
        set_state(&subject, new_state);
        sleep(1);
    }

    return 0;
}