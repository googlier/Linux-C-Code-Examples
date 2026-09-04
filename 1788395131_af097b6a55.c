#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer pattern implementation
typedef struct Observer {
    void (*update)(void*);
} Observer;

typedef struct Subject {
    Observer* observers;
    int count;
    void (*add_observer)(struct Subject*, Observer*);
    void (*remove_observer)(struct Subject*, Observer*);
    void (*notify_observers)(struct Subject*);
} Subject;

void subject_add_observer(Subject* s, Observer* o) {
    s->observers[s->count++] = o;
}

void subject_remove_observer(Subject* s, Observer* o) {
    for (int i = 0; i < s->count; i++) {
        if (s->observers[i] == o) {
            s->observers[i] = s->observers[s->count - 1];
            s->count--;
            break;
        }
    }
}

void subject_notify_observers(Subject* s) {
    for (int i = 0; i < s->count; i++) {
        s->observers[i].update(s);
    }
}

// Random number generator
int random_number(int min, int max) {
    return min + rand() % (max - min + 1);
}

// Subject implementation
Subject subject = {
    .observers = (Observer*)malloc(10 * sizeof(Observer)),
    .count = 0,
    .add_observer = subject_add_observer,
    .remove_observer = subject_remove_observer,
    .notify_observers = subject_notify_observers
};

// Observer implementation
void observer_update(void* context) {
    Subject* s = (Subject*)context;
    printf("Random number: %d\n", random_number(1, 100));
}

int main() {
    srand(time(NULL));
    Observer observer = { observer_update };
    subject.add_observer(&subject, &observer);
    subject.notify_observers(&subject);
    free(subject.observers);
    return 0;
}