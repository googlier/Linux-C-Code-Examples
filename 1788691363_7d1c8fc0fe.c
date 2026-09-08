#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(struct Observer *, int);
} Observer;

typedef struct Subject {
    int value;
    Observer *observers;
    int count;
    void (*attach)(struct Subject *, Observer *);
    void (*detach)(struct Subject *, Observer *);
    void (*notify)(struct Subject *);
} Subject;

void attach(Subject *subject, Observer *observer) {
    subject->observers[subject->count++] = observer;
}

void detach(Subject *subject, Observer *observer) {
    for (int i = 0; i < subject->count; i++) {
        if (subject->observers[i] == observer) {
            for (; i < subject->count - 1; i++) {
                subject->observers[i] = subject->observers[i + 1];
            }
            subject->count--;
            break;
        }
    }
}

void notify(Subject *subject) {
    for (int i = 0; i < subject->count; i++) {
        subject->observers[i]->update(subject->observers[i], subject->value);
    }
}

void update(Observer *observer, int value) {
    printf("Observer received value: %d\n", value);
}

int main() {
    srand(time(NULL));
    Subject subject = {0, NULL, 0, attach, detach, notify};
    Observer observer1 = {update};
    Observer observer2 = {update};

    subject.observers = (Observer *)malloc(2 * sizeof(Observer));
    attach(&subject, &observer1);
    attach(&subject, &observer2);

    for (int i = 0; i < 5; i++) {
        subject.value = rand() % 100;
        notify(&subject);
    }

    free(subject.observers);
    return 0;
}