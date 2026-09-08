#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer *next;
} Observer;

typedef struct Subject {
    int data;
    Observer *observers;
} Subject;

void add_observer(Subject *s, Observer *o) {
    o->next = s->observers;
    s->observers = o;
}

void notify_observers(Subject *s) {
    Observer *o = s->observers;
    while (o) {
        o->update(s->data);
        o = o->next;
    }
}

void update_observer(Observer *o, int data) {
    printf("Observer received data: %d\n", data);
}

int main() {
    srand(time(NULL));
    Subject s = {rand() % 100, NULL};
    Observer o1 = {update_observer, NULL};
    Observer o2 = {update_observer, NULL};
    add_observer(&s, &o1);
    add_observer(&s, &o2);
    for (int i = 0; i < 5; i++) {
        s.data = rand() % 100;
        notify_observers(&s);
    }
    return 0;
}