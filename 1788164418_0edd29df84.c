#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    struct Observer *next;
    void (*update)(struct Observer *, int);
} Observer;

typedef struct Subject {
    Observer *observers;
    int state;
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
    Observer *observer = subject->observers;
    while (observer != NULL) {
        observer->update(observer, subject->state);
        observer = observer->next;
    }
}

void updateTemperature(Observer *observer, int temperature) {
    printf("Temperature: %d\n", temperature);
}

int main() {
    srand(time(NULL));
    Subject weatherStation;
    weatherStation.observers = NULL;
    weatherStation.state = 25;

    Observer tempObserver;
    tempObserver.next = NULL;
    tempObserver.update = updateTemperature;

    attach(&weatherStation, &tempObserver);

    for (int i = 0; i < 10; i++) {
        weatherStation.state = rand() % 50;
        notify(&weatherStation);
    }

    detach(&weatherStation, &tempObserver);

    return 0;
}