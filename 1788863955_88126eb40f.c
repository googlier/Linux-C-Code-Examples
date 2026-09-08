#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int);
} Observer;

typedef struct Subject {
    Observer *observers;
    int numObservers;
    int value;
} Subject;

void Subject_addObserver(Subject *s, Observer *o) {
    s->observers[s->numObservers++] = o;
}

void Subject_notify(Subject *s) {
    for (int i = 0; i < s->numObservers; i++) {
        s->observers[i].update(s->value);
    }
}

void Observer_update(Observer *o, int newValue) {
    printf("Observer received value: %d\n", newValue);
}

int main() {
    srand(time(0));

    Subject s = {NULL, 0, 0};
    Observer o = {Observer_update};

    Subject_addObserver(&s, &o);

    for (int i = 0; i < 5; i++) {
        s.value = rand() % 100;
        Subject_notify(&s);
    }

    return 0;
}