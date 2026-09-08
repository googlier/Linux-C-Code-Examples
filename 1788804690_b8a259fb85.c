#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    struct Observer *next;
    void (*update)(int value);
} Observer;

typedef struct Subject {
    Observer *observers;
    void (*attach)(Observer *observer);
    void (*detach)(Observer *observer);
    void (*notify)(int value);
} Subject;

void attach(Observer *observer) {
    if (!observer) return;
    observer->next = subject.observers;
    subject.observers = observer;
}

void detach(Observer *observer) {
    if (!observer) return;
    Observer *current = subject.observers;
    Observer *prev = NULL;
    while (current) {
        if (current == observer) {
            if (prev) {
                prev->next = current->next;
            } else {
                subject.observers = current->next;
            }
            free(observer);
            return;
        }
        prev = current;
        current = current->next;
    }
}

void notify(int value) {
    Observer *current = subject.observers;
    while (current) {
        current->update(value);
        current = current->next;
    }
}

void update(int value) {
    printf("Value updated: %d\n", value);
}

Subject subject = {NULL, attach, detach, notify};

int main() {
    srand(time(NULL));
    Observer observer1 = {NULL, update};
    Observer observer2 = {NULL, update};

    attach(&observer1);
    attach(&observer2);

    for (int i = 0; i < 5; i++) {
        notify(rand() % 100);
    }

    detach(&observer1);
    notify(rand() % 100);

    return 0;
}