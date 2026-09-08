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
} Subject;

void attach(Subject *subject, Observer *observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void detach(Subject *subject, Observer *observer) {
    Observer *current = subject->observers;
    Observer *prev = NULL;

    while (current != NULL) {
        if (current == observer) {
            if (prev == NULL) {
                subject->observers = current->next;
            } else {
                prev->next = current->next;
            }
            break;
        }
        prev = current;
        current = current->next;
    }
}

void notify(Subject *subject) {
    Observer *current = subject->observers;
    while (current != NULL) {
        current->update(subject->data);
        current = current->next;
    }
}

// Subject
void set_data(Subject *subject, int data) {
    subject->data = data;
    notify(subject);
}

// Observers
void print_data(int data) {
    printf("Data: %d\n", data);
}

int main() {
    srand(time(NULL));
    Subject subject;
    subject.data = 0;
    subject.observers = NULL;

    Observer observer1;
    observer1.update = print_data;

    Observer observer2;
    observer2.update = print_data;

    attach(&subject, &observer1);
    attach(&subject, &observer2);

    for (int i = 0; i < 10; i++) {
        set_data(&subject, rand() % 100);
        sleep(1);
    }

    detach(&subject, &observer1);
    detach(&subject, &observer2);

    return 0;
}