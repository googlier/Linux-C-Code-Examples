#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Design Pattern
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

void notify(Subject *subject) {
    Observer *observer = subject->observers;
    while (observer != NULL) {
        observer->update(subject->data);
        observer = observer->next;
    }
}

void observerUpdate(int data) {
    printf("Data updated to: %d\n", data);
}

// Problem: Implement a program that generates a random number every second and notifies observers

int main() {
    srand(time(NULL));
    Subject subject;
    subject.observers = NULL;

    Observer observer1;
    observer1.update = observerUpdate;
    observer1.next = NULL;

    attach(&subject, &observer1);

    while (1) {
        subject.data = rand() % 100;
        notify(&subject);
        sleep(1);
    }

    return 0;
}