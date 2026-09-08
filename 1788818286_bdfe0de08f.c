#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer Observer;
typedef struct Subject Subject;

struct Observer {
    void (*update)(Subject *, int);
    Observer *next;
};

struct Subject {
    int state;
    Observer *observers;
};

void attach(Subject *s, Observer *o) {
    o->next = s->observers;
    s->observers = o;
}

void notify(Subject *s, int state) {
    s->state = state;
    Observer *o = s->observers;
    while (o != NULL) {
        o->update(s, state);
        o = o->next;
    }
}

void updateObserver(Subject *s, int state) {
    printf("Observer: State updated to %d\n", state);
}

int main() {
    srand(time(0));

    Subject s = {0, NULL};
    Observer o1 = {updateObserver, NULL};
    Observer o2 = {updateObserver, NULL};

    attach(&s, &o1);
    attach(&s, &o2);

    int randomState = rand() % 100;
    notify(&s, randomState);

    return 0;
}