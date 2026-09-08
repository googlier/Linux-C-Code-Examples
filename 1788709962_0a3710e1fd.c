#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer *next;
} Observer;

typedef struct Subject {
    int value;
    Observer *observers;
} Subject;

void attach(Subject *subject, Observer *observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void notify(Subject *subject) {
    Observer *observer = subject->observers;
    while (observer) {
        observer->update(subject->value);
        observer = observer->next;
    }
}

void setValue(Subject *subject, int value) {
    subject->value = value;
    notify(subject);
}

void updateObserver(Observer *observer, int value) {
    printf("Observer received value: %d\n", value);
}

int main() {
    srand(time(NULL));
    Subject subject = {0, NULL};
    Observer observer1 = {updateObserver, NULL};
    Observer observer2 = {updateObserver, NULL};

    attach(&subject, &observer1);
    attach(&subject, &observer2);

    for (int i = 0; i < 5; i++) {
        setValue(&subject, rand() % 100);
    }

    return 0;
}