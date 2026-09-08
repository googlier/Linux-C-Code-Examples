#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer *next;
} Observer;

typedef struct Subject {
    int value;
    Observer *observers;
} Subject;

void Subject_add_observer(Subject *s, Observer *o) {
    o->next = s->observers;
    s->observers = o;
}

void Subject_notify(Subject *s) {
    Observer *o = s->observers;
    while (o) {
        o->update(s->value);
        o = o->next;
    }
}

// Problem: Generate a random number and notify all observers when it changes

int main() {
    srand(time(NULL));

    Subject s = {0, NULL};
    Observer o1 = {.update = printf, .next = NULL};
    Observer o2 = {.update = printf, .next = NULL};

    Subject_add_observer(&s, &o1);
    Subject_add_observer(&s, &o2);

    for (int i = 0; i < 5; i++) {
        s.value = rand() % 100;
        printf("Random number: %d\n", s.value);
        Subject_notify(&s);
    }

    return 0;
}