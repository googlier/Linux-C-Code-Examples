#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
#define MAX_OBSERVERS 10

typedef struct Observer {
    int value;
    struct Observer* next;
} Observer;

typedef struct Subject {
    Observer* observers[MAX_OBSERVERS];
    int count;
} Subject;

void attach(Subject* subject, Observer* observer) {
    if (subject->count < MAX_OBSERVERS) {
        subject->observers[subject->count++] = observer;
    }
}

void notify(Subject* subject, int newValue) {
    for (int i = 0; i < subject->count; i++) {
        subject->observers[i]->value = newValue;
    }
}

void update(Observer* observer) {
    printf("Observer value updated to: %d\n", observer->value);
}

int main() {
    srand(time(NULL));
    Subject subject;
    subject.count = 0;

    Observer observers[MAX_OBSERVERS];
    for (int i = 0; i < MAX_OBSERVERS; i++) {
        observers[i].value = 0;
        observers[i].next = NULL;
        attach(&subject, &observers[i]);
    }

    int randomValue = rand() % 100;
    notify(&subject, randomValue);

    for (int i = 0; i < MAX_OBSERVERS; i++) {
        update(&observers[i]);
    }

    return 0;
}