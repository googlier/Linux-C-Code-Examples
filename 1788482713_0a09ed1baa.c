#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Observer Pattern
typedef struct Observer {
    int (*update)(int);
    struct Observer *next;
} Observer;

typedef struct Subject {
    int value;
    Observer *observers;
} Subject;

void add_observer(Subject *subject, Observer *observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void notify_observers(Subject *subject) {
    Observer *observer = subject->observers;
    while (observer != NULL) {
        observer->update(subject->value);
        observer = observer->next;
    }
}

int update_observer(int value) {
    printf("Observer updated with value: %d\n", value);
    return 0;
}

// Subject
Subject my_subject = {0, NULL};

// Observers
Observer observer1 = {update_observer, NULL};
Observer observer2 = {update_observer, NULL};

int main() {
    srand(time(NULL));

    add_observer(&my_subject, &observer1);
    add_observer(&my_subject, &observer2);

    for (int i = 0; i < 5; i++) {
        my_subject.value = rand() % MAX_NUM;
        notify_observers(&my_subject);
        sleep(1);
    }

    return 0;
}