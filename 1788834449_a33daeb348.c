#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    struct Observer *next;
    void (*update)(int);
} Observer;

typedef struct Subject {
    Observer *observers;
    void (*attach)(Observer*);
    void (*detach)(Observer*);
    void (*notify)(int);
} Subject;

void attach(Subject *s, Observer *o) {
    o->next = s->observers;
    s->observers = o;
}

void detach(Subject *s, Observer *o) {
    Observer *current = s->observers;
    Observer *previous = NULL;
    while (current) {
        if (current == o) {
            if (previous) {
                previous->next = current->next;
            } else {
                s->observers = current->next;
            }
            free(o);
            return;
        }
        previous = current;
        current = current->next;
    }
}

void notify(Subject *s, int value) {
    Observer *current = s->observers;
    while (current) {
        current->update(value);
        current = current->next;
    }
}

void update(int value) {
    printf("Observed value: %d\n", value);
}

int main() {
    srand(time(NULL));
    Subject s = {NULL, attach, detach, notify};
    Observer o = {NULL, update};
    attach(&s, &o);

    int value = rand() % 100;
    notify(&s, value);

    return 0;
}