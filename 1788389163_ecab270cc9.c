#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    int (*update)(int);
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
    while (observer) {
        observer->update(subject->data);
        observer = observer->next;
    }
}

int updateA(int value) {
    printf("Observer A: %d\n", value);
    return 0;
}

int updateB(int value) {
    printf("Observer B: %d\n", value * 2);
    return 0;
}

int main() {
    srand(time(0));
    Subject subject = {rand() % 100, NULL};
    Observer observerA = {updateA, NULL};
    Observer observerB = {updateB, NULL};

    attach(&subject, &observerA);
    attach(&subject, &observerB);

    for (int i = 0; i < 5; i++) {
        subject.data = rand() % 100;
        notify(&subject);
    }

    return 0;
}