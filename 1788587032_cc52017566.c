#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Observer pattern implementation
typedef struct Observer {
    void (*update)(struct Observer*, int);
} Observer;

typedef struct Subject {
    int value;
    Observer* observers[10];
    int count;
    void (*attach)(struct Subject*, struct Observer*);
    void (*detach)(struct Subject*, struct Observer*);
    void (*notify)(struct Subject*);
} Subject;

void subject_attach(Subject* s, Observer* o) {
    s->observers[s->count++] = o;
}

void subject_detach(Subject* s, Observer* o) {
    for (int i = 0; i < s->count; i++) {
        if (s->observers[i] == o) {
            s->observers[i] = s->observers[--s->count];
            break;
        }
    }
}

void subject_notify(Subject* s) {
    for (int i = 0; i < s->count; i++) {
        s->observers[i]->update(s->observers[i], s->value);
    }
}

void observer_update(Observer* o, int value) {
    printf("Value received: %d\n", value);
}

int main() {
    Subject s;
    s.value = 0;
    s.count = 0;
    s.attach = subject_attach;
    s.detach = subject_detach;
    s.notify = subject_notify;

    Observer o1, o2;
    o1.update = observer_update;
    o2.update = observer_update;

    s.attach(&s, &o1);
    s.attach(&s, &o2);

    s.value = 10;
    s.notify(&s);

    s.detach(&s, &o1);

    s.value = 20;
    s.notify(&s);

    return 0;
}