#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    struct Observer *next;
    void (*update)(struct Observer *, int);
} Observer;

typedef struct Subject {
    Observer *observers;
    void (*attach)(struct Subject *, Observer *);
    void (*detach)(struct Subject *, Observer *);
    void (*notify)(struct Subject *, int);
} Subject;

void attach(Subject *s, Observer *o) {
    o->next = s->observers;
    s->observers = o;
}

void detach(Subject *s, Observer *o) {
    Observer *current = s->observers;
    Observer *prev = NULL;
    while (current != NULL) {
        if (current == o) {
            if (prev == NULL) {
                s->observers = current->next;
            } else {
                prev->next = current->next;
            }
            free(o);
            return;
        }
        prev = current;
        current = current->next;
    }
}

void notify(Subject *s, int value) {
    Observer *current = s->observers;
    while (current != NULL) {
        current->update(current, value);
        current = current->next;
    }
}

void update(Observer *o, int value) {
    printf("Observer received: %d\n", value);
}

int main() {
    Subject s;
    s.observers = NULL;
    s.attach = attach;
    s.detach = detach;
    s.notify = notify;

    Observer o1, o2;
    o1.next = NULL;
    o1.update = update;
    o2.next = NULL;
    o2.update = update;

    s.attach(&s, &o1);
    s.attach(&s, &o2);

    srand(time(NULL));
    for (int i = 0; i < 5; i++) {
        int random_value = rand() % 100;
        s.notify(&s, random_value);
        sleep(1);
    }

    s.detach(&s, &o1);
    s.detach(&s, &o2);

    return 0;
}