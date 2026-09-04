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
    void (*attach)(struct Subject*, Observer*);
    void (*detach)(struct Subject*, Observer*);
    void (*notify)(struct Subject*);
} Subject;

void attach(Subject* s, Observer* o) {
    if (s->count < 10) {
        s->observers[s->count++] = o;
    }
}

void detach(Subject* s, Observer* o) {
    for (int i = 0; i < s->count; i++) {
        if (s->observers[i] == o) {
            for (int j = i; j < s->count - 1; j++) {
                s->observers[j] = s->observers[j + 1];
            }
            s->count--;
            break;
        }
    }
}

void notify(Subject* s) {
    for (int i = 0; i < s->count; i++) {
        s->observers[i]->update(s);
    }
}

// Concrete Subject
typedef struct ConcreteSubject {
    Subject s;
    int data;
} ConcreteSubject;

void ConcreteSubject_init(ConcreteSubject* cs, int initial_data) {
    cs->s.attach = (void (*)(Subject*, Observer*))attach;
    cs->s.detach = (void (*)(Subject*, Observer*))detach;
    cs->s.notify = (void (*)(Subject*))notify;
    cs->data = initial_data;
    cs->s.count = 0;
}

void update(Observer* o) {
    printf("Observer notified!\n");
}

int main() {
    srand(time(NULL));

    ConcreteSubject cs;
    ConcreteSubject_init(&cs, 0);

    Observer o1 = {update};
    Observer o2 = {update};

    cs.s.attach(&cs.s, &o1);
    cs.s.attach(&cs.s, &o2);

    cs.data = rand() % 100;
    cs.s.notify(&cs.s);

    cs.s.detach(&cs.s, &o1);

    cs.data = rand() % 100;
    cs.s.notify(&cs.s);

    return 0;
}