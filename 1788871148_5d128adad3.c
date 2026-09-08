#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.data = value;
        instance.instance = &instance;
    }
    return instance.instance;
}

// Observer Pattern
typedef struct Observer {
    void (*update)(struct Observer*, int);
} Observer;

typedef struct Subject {
    int value;
    Observer *observers[10];
    int observerCount;
    struct Subject *self;
} Subject;

void attach(Subject *self, Observer *observer) {
    self->observers[self->observerCount++] = observer;
}

void notify(Subject *self, int value) {
    for (int i = 0; i < self->observerCount; i++) {
        self->observers[i]->update(self->observers[i], value);
    }
}

void update(Observer *observer, int value) {
    printf("Observer got notified with value: %d\n", value);
}

int main() {
    srand(time(0));
    int value = rand() % 100;

    Subject subject;
    subject.value = value;
    subject.observerCount = 0;
    subject.self = &subject;

    Observer observer;
    observer.update = update;

    attach(&subject, &observer);

    value = rand() % 100;
    subject.value = value;
    notify(&subject, value);

    return 0;
}