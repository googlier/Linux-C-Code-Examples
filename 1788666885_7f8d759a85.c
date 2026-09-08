#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Design Pattern
typedef struct Observer {
    struct Observer *next;
    void (*update)(void);
} Observer;

typedef struct Subject {
    Observer *observers;
    int value;
    void (*attach)(struct Subject *s, Observer *o);
    void (*detach)(struct Subject *s, Observer *o);
    void (*notify)(struct Subject *s);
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
            break;
        }
        prev = current;
        current = current->next;
    }
}

void notify(Subject *s) {
    Observer *current = s->observers;
    while (current != NULL) {
        current->update();
        current = current->next;
    }
}

void update(void) {
    printf("Value has changed!\n");
}

int main() {
    srand(time(NULL));

    Subject s = {NULL, 0, attach, detach, notify};
    Observer o1 = {NULL, update};
    Observer o2 = {NULL, update};

    s.attach(&s, &o1);
    s.attach(&s, &o2);

    s.value = rand() % 100;
    s.notify(&s);

    s.detach(&s, &o1);

    s.value = rand() % 100;
    s.notify(&s);

    return 0;
}