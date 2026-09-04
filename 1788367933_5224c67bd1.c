#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(int value);
} Observer;

typedef struct Subject {
    Observer *observers[10];
    int count;
    void (*attach)(struct Subject*, Observer*);
    void (*detach)(struct Subject*, Observer*);
    void (*notify)(struct Subject*);
} Subject;

void Subject_attach(Subject *s, Observer *o) {
    s->observers[s->count++] = o;
}

void Subject_detach(Subject *s, Observer *o) {
    int i;
    for (i = 0; i < s->count; i++) {
        if (s->observers[i] == o) {
            s->observers[i] = s->observers[--s->count];
            break;
        }
    }
}

void Subject_notify(Subject *s) {
    int i;
    for (i = 0; i < s->count; i++) {
        s->observers[i]->update(rand() % 100);
    }
}

// Subject implementation
Subject s = {0};

// Observer implementation
void Observer_update(int value) {
    printf("Observed value: %d\n", value);
}

int main() {
    srand(time(0));

    // Attach observers
    Observer o1 = {.update = Observer_update};
    Observer o2 = {.update = Observer_update};
    Subject_attach(&s, &o1);
    Subject_attach(&s, &o2);

    // Notify observers
    for (int i = 0; i < 5; i++) {
        Subject_notify(&s);
        sleep(1);
    }

    // Detach observers
    Subject_detach(&s, &o1);
    Subject_detach(&s, &o2);

    return 0;
}