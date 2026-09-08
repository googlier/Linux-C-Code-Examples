#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer *next;
} Observer;

typedef struct Subject {
    int data;
    Observer *observers;
} Subject;

void attach(Subject *s, Observer *o) {
    o->next = s->observers;
    s->observers = o;
}

void detach(Subject *s, Observer *o) {
    Observer *current = s->observers;
    Observer *prev = NULL;
    while (current) {
        if (current == o) {
            if (prev) {
                prev->next = current->next;
            } else {
                s->observers = current->next;
            }
            free(o);
            return;
        }
        prev = current;
        current = current->next;
    }
}

void notify(Subject *s) {
    Observer *current = s->observers;
    while (current) {
        current->update(s->data);
        current = current->next;
    }
}

void update1(int data) {
    printf("Observer 1: %d\n", data);
}

void update2(int data) {
    printf("Observer 2: %d\n");
}

int main() {
    srand(time(NULL));

    Subject s = {0, NULL};
    Observer o1 = {update1, NULL};
    Observer o2 = {update2, NULL};

    attach(&s, &o1);
    attach(&s, &o2);

    for (int i = 0; i < 5; i++) {
        s.data = rand() % 100;
        notify(&s);
    }

    detach(&s, &o1);
    detach(&s, &o2);

    return 0;
}