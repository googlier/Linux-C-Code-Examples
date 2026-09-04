#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer* next;
} Observer;

typedef struct Subject {
    int value;
    Observer* observers;
} Subject;

void add_observer(Subject* subject, Observer* observer) {
    if (subject->observers == NULL) {
        subject->observers = observer;
    } else {
        Observer* current = subject->observers;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = observer;
    }
}

void remove_observer(Subject* subject, Observer* observer) {
    if (subject->observers == observer) {
        subject->observers = observer->next;
        return;
    }
    Observer* current = subject->observers;
    while (current->next != observer && current->next != NULL) {
        current = current->next;
    }
    if (current->next != NULL) {
        current->next = observer->next;
    }
}

void notify_observers(Subject* subject) {
    Observer* observer = subject->observers;
    while (observer != NULL) {
        observer->update(subject->value);
        observer = observer->next;
    }
}

void observer_update(int value) {
    printf("Observed value: %d\n", value);
}

// Main program
int main() {
    srand(time(NULL));
    Subject subject = {0, NULL};
    Observer observer = {observer_update, NULL};
    add_observer(&subject, &observer);

    for (int i = 0; i < 5; i++) {
        subject.value = rand() % 100;
        notify_observers(&subject);
        sleep(1);
    }

    remove_observer(&subject, &observer);
    return 0;
}