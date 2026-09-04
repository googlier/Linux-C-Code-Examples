#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(struct Observer*, int);
} Observer;

typedef struct Subject {
    int state;
    Observer* observers[10];
    int count;
} Subject;

void Subject_attach(Subject* s, Observer* o) {
    s->observers[s->count++] = o;
}

void Subject_detach(Subject* s, Observer* o) {
    int i;
    for (i = 0; i < s->count; i++) {
        if (s->observers[i] == o) {
            s->observers[i] = s->observers[--s->count];
            break;
        }
    }
}

void Subject_notify(Subject* s) {
    int i;
    for (i = 0; i < s->count; i++) {
        s->observers[i]->update(s->observers[i], s->state);
    }
}

void Observer_update(Observer* o, int state) {
    printf("State updated to %d\n", state);
}

int main() {
    srand(time(0));
    Subject s;
    s.state = 0;
    s.count = 0;

    Observer o1 = {Observer_update};
    Observer o2 = {Observer_update};

    Subject_attach(&s, &o1);
    Subject_attach(&s, &o2);

    for (int i = 0; i < 5; i++) {
        s.state = rand() % 100;
        Subject_notify(&s);
        sleep(1);
    }

    Subject_detach(&s, &o1);
    Subject_detach(&s, &o2);

    return 0;
}