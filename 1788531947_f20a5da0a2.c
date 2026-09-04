#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern

typedef struct Observer {
    void (*update)(int);
} Observer;

typedef struct Subject {
    int value;
    Observer* observers;
    int count;
} Subject;

void attach(Subject* s, Observer* o) {
    s->observers[s->count++] = o;
}

void notify(Subject* s) {
    for (int i = 0; i < s->count; i++) {
        s->observers[i]->update(s->value);
    }
}

void updateObserver(int newValue) {
    printf("Value updated to %d\n", newValue);
}

int main() {
    srand(time(NULL));
    Subject s;
    s.value = 0;
    s.count = 0;
    Observer o;
    o.update = updateObserver;

    attach(&s, &o);

    for (int i = 0; i < 5; i++) {
        s.value = rand() % 100;
        notify(&s);
    }

    return 0;
}