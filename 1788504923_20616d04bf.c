#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Design Pattern Implementation
typedef struct Observer {
    void (*update)(int);
    struct Observer *next;
} Observer;

typedef struct Subject {
    int data;
    Observer *observers;
} Subject;

void add_observer(Subject *subject, Observer *observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void remove_observer(Subject *subject, Observer *observer) {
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

void notify_observers(Subject *subject) {
    Observer *observer = subject->observers;
    while (observer != NULL) {
        observer->update(subject->data);
        observer = observer->next;
    }
}

void set_data(Subject *subject, int data) {
    subject->data = data;
    notify_observers(subject);
}

void update_observer(Observer *observer, int data) {
    printf("Observer received data: %d\n", data);
}

int main() {
    Subject subject;
    subject.data = 0;
    subject.observers = NULL;

    Observer observer1;
    observer1.update = update_observer;
    Observer observer2;
    observer2.update = update_observer;

    add_observer(&subject, &observer1);
    add_observer(&subject, &observer2);

    srand(time(NULL));
    for (int i = 0; i < 5; i++) {
        set_data(&subject, rand() % 100);
        sleep(1);
    }

    remove_observer(&subject, &observer1);

    for (int i = 0; i < 5; i++) {
        set_data(&subject, rand() % 100);
        sleep(1);
    }

    return 0;
}