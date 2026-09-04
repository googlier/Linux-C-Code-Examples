#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer *next;
} Observer;

typedef struct Subject {
    Observer *observers;
    int value;
} Subject;

void attach(Subject *s, Observer *o) {
    o->next = s->observers;
    s->observers = o;
}

void detach(Subject *s, Observer *o) {
    Observer *current = s->observers;
    Observer *prev = NULL;
    while (current != NULL) {
        if (current == o) {
            if (prev == NULL) {
                s->observers = current->next;
            } else {
                prev->next = current->next;
            }
            return;
        }
        prev = current;
        current = current->next;
    }
}

void notify(Subject *s) {
    Observer *current = s->observers;
    while (current != NULL) {
        current->update(s->value);
        current = current->next;
    }
}

void updateObserver(int value) {
    printf("Observer received: %d\n", value);
}

int main() {
    srand(time(NULL));
    Subject subject;
    subject.observers = NULL;
    subject.value = 0;

    Observer observer1;
    observer1.update = updateObserver;
    observer1.next = NULL;

    Observer observer2;
    observer2.update = updateObserver;
    observer2.next = NULL;

    attach(&subject, &observer1);
    attach(&subject, &observer2);

    for (int i = 0; i < 5; i++) {
        subject.value = rand() % 100;
        notify(&subject);
    }

    detach(&subject, &observer1);
    detach(&subject, &observer2);

    return 0;
}