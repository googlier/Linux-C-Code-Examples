#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern

typedef struct Observer {
    void (*update)(int);
    struct Observer *next;
} Observer;

typedef struct Subject {
    int state;
    Observer *observers;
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
            break;
        }
        prev = current;
        current = current->next;
    }
}

void notify(Subject *s) {
    Observer *current = s->observers;
    while (current != NULL) {
        current->update(s->state);
        current = current->next;
    }
}

void observerUpdate1(int state) {
    printf("Observer 1 updated with state: %d\n", state);
}

void observerUpdate2(int state) {
    printf("Observer 2 updated with state: %d\n", state);
}

int main() {
    srand(time(NULL));

    Subject subject;
    subject.state = 0;
    subject.observers = NULL;

    Observer observer1;
    observer1.update = observerUpdate1;
    observer1.next = NULL;

    Observer observer2;
    observer2.update = observerUpdate2;
    observer2.next = NULL;

    attach(&subject, &observer1);
    attach(&subject, &observer2);

    subject.state = rand() % 100;
    notify(&subject);

    detach(&subject, &observer1);
    subject.state = rand() % 100;
    notify(&subject);

    return 0;
}