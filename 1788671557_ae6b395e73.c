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
    void (*attach)(struct Subject *, struct Observer *);
    void (*detach)(struct Subject *, struct Observer *);
    void (*notify)(struct Subject *);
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
            free(current);
            return;
        }
        prev = current;
        current = current->next;
    }
}

void notify(Subject *s) {
    Observer *current = s->observers;
    while (current != NULL) {
        current->update(current, s->state);
        current = current->next;
    }
}

void update(Observer *o, int state) {
    printf("Observer received update: %d\n", state);
}

// Subject implementation
void subject_update_state(Subject *s, int state) {
    s->state = state;
    notify(s);
}

Subject subject = {NULL, 0, attach, detach, subject_update_state};

// Observer implementation
Observer observer = {NULL, update};

int main() {
    srand(time(NULL));
    subject.attach(&subject, &observer);
    subject.update_state(&subject, rand() % 100);
    subject.detach(&subject, &observer);
    subject.update_state(&subject, rand() % 100);
    return 0;
}