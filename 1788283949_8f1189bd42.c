#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Observer Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer *next;
} Observer;

typedef struct Subject {
    int data;
    Observer *observers;
} Subject;

void Subject_addObserver(Subject *s, Observer *o) {
    o->next = s->observers;
    s->observers = o;
}

void Subject_notify(Subject *s) {
    Observer *o = s->observers;
    while (o != NULL) {
        o->update(s->data);
        o = o->next;
    }
}

void Observer_update(Observer *o, int data) {
    printf("Data updated to: %d\n", data);
}

int main() {
    srand(time(NULL));
    Subject s = {rand() % 100, NULL};
    Observer o1 = {Observer_update, NULL};
    Observer o2 = {Observer_update, NULL};

    Subject_addObserver(&s, &o1);
    Subject_addObserver(&s, &o2);

    s.data = rand() % 100;
    Subject_notify(&s);

    s.data = rand() % 100;
    Subject_notify(&s);

    return 0;
}