#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer pattern implementation
typedef struct Observer {
    void (*update)(struct Observer *, int);
} Observer;

typedef struct Subject {
    Observer *observers[10];
    int num_observers;
    int data;
    void (*attach)(struct Subject *, Observer *);
    void (*detach)(struct Subject *, Observer *);
    void (*notify)(struct Subject *);
} Subject;

void attach(Subject *s, Observer *o) {
    s->observers[s->num_observers++] = o;
}

void detach(Subject *s, Observer *o) {
    for (int i = 0; i < s->num_observers; i++) {
        if (s->observers[i] == o) {
            s->observers[i] = s->observers[--s->num_observers];
            break;
        }
    }
}

void notify(Subject *s) {
    for (int i = 0; i < s->num_observers; i++) {
        s->observers[i]->update(s->observers[i], s->data);
    }
}

void update(Observer *o, int data) {
    printf("Data updated to: %d\n", data);
}

int main() {
    Subject s = {.attach = attach, .detach = detach, .notify = notify, .data = 0};
    Observer o = {.update = update};

    s.attach(&s, &o);

    srand(time(NULL));
    for (int i = 0; i < 5; i++) {
        s.data = rand() % 100;
        s.notify(&s);
        sleep(1);
    }

    s.detach(&s, &o);

    return 0;
}