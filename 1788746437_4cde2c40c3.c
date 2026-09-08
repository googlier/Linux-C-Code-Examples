#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Observer Pattern
typedef struct Observer {
    int value;
    struct Observer *next;
} Observer;

typedef struct Subject {
    int value;
    Observer *observers;
} Subject;

void update(Subject *s, int value) {
    s->value = value;
    Observer *observer = s->observers;
    while (observer) {
        observer->value = value;
        observer = observer->next;
    }
}

void addObserver(Subject *s, Observer *o) {
    o->next = s->observers;
    s->observers = o;
}

void removeObserver(Subject *s, Observer *o) {
    Observer *current = s->observers;
    Observer *previous = NULL;
    while (current) {
        if (current == o) {
            if (previous) {
                previous->next = current->next;
            } else {
                s->observers = current->next;
            }
            break;
        }
        previous = current;
        current = current->next;
    }
}

// Problem: Implement a program that generates random numbers between 1 and 100 every second and notifies all observers about the new value.

int main() {
    srand(time(NULL));
    Subject subject = {0, NULL};
    Observer observer1 = {0, NULL};
    Observer observer2 = {0, NULL};

    addObserver(&subject, &observer1);
    addObserver(&subject, &observer2);

    while (1) {
        int randomValue = rand() % MAX + 1;
        update(&subject, randomValue);
        printf("Subject: %d, Observer1: %d, Observer2: %d\n", subject.value, observer1.value, observer2.value);
        sleep(1);
    }

    removeObserver(&subject, &observer1);
    removeObserver(&subject, &observer2);

    return 0;
}