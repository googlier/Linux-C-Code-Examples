#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(struct Observer*);
} Observer;

typedef struct Subject {
    Observer* observers[10];
    int count;
    int state;
    void (*register_observer)(struct Subject*, Observer*);
    void (*notify_observers)(struct Subject*);
} Subject;

void Subject_register_observer(Subject* s, Observer* o) {
    s->observers[s->count++] = o;
}

void Subject_notify_observers(Subject* s) {
    for(int i = 0; i < s->count; i++) {
        s->observers[i]->update(s->observers[i]);
    }
}

void Observer_update(Observer* o) {
    printf("Observer updated\n");
}

int main() {
    srand(time(NULL));
    Subject s;
    s.count = 0;
    s.state = 0;
    s.register_observer = Subject_register_observer;
    s.notify_observers = Subject_notify_observers;

    Observer o;
    o.update = Observer_update;

    s.register_observer(&s, &o);

    s.state = rand() % 2;
    if(s.state) {
        s.notify_observers(&s);
    }

    return 0;
}