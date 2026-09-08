#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Observer Pattern
typedef struct Observer {
    void (*update)(struct Observer*, int);
} Observer;

typedef struct Subject {
    int value;
    Observer* observers[SIZE];
    int count;
    void (*attach)(struct Subject*, Observer*);
    void (*detach)(struct Subject*, Observer*);
    void (*notify)(struct Subject*);
} Subject;

void attach(Subject* s, Observer* o) {
    s->observers[s->count++] = o;
}

void detach(Subject* s, Observer* o) {
    int i;
    for (i = 0; i < s->count; i++) {
        if (s->observers[i] == o) {
            s->observers[i] = s->observers[s->count - 1];
            s->count--;
            break;
        }
    }
}

void notify(Subject* s) {
    int i;
    for (i = 0; i < s->count; i++) {
        s->observers[i]->update(s, s->value);
    }
}

void update(Observer* o, int v) {
    printf("Observer got value: %d\n", v);
}

int main() {
    srand(time(0));
    Subject s = {0, {NULL}, 0, attach, detach, notify};
    Observer o = {update};

    attach(&s, &o);

    for (int i = 0; i < 5; i++) {
        s.value = rand() % 100;
        s.notify(&s);
        sleep(1);
    }

    detach(&s, &o);

    return 0;
}