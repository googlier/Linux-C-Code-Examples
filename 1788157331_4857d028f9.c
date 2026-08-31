#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Design Pattern
typedef struct Observer {
    void (*update)(struct Observer*, int);
} Observer;

typedef struct Subject {
    Observer *observers[10];
    int num_observers;
    int value;
    void (*attach)(struct Subject*, struct Observer*);
    void (*detach)(struct Subject*, struct Observer*);
    void (*notify)(struct Subject*);
} Subject;

void attach(Subject *s, Observer *o) {
    s->observers[s->num_observers++] = o;
}

void detach(Subject *s, Observer *o) {
    for (int i = 0; i < s->num_observers; i++) {
        if (s->observers[i] == o) {
            for (int j = i; j < s->num_observers - 1; j++) {
                s->observers[j] = s->observers[j + 1];
            }
            s->num_observers--;
            break;
        }
    }
}

void notify(Subject *s) {
    for (int i = 0; i < s->num_observers; i++) {
        s->observers[i]->update(s->observers[i], s->value);
    }
}

void update(Observer *o, int v) {
    printf("Value updated to: %d\n", v);
}

int main() {
    srand(time(NULL));

    Subject subject;
    Observer observer;

    subject.attach = attach;
    subject.detach = detach;
    subject.notify = notify;
    subject.value = 0;
    subject.num_observers = 0;

    observer.update = update;

    subject.attach(&subject, &observer);

    for (int i = 0; i < 5; i++) {
        subject.value = rand() % 100;
        subject.notify(&subject);
    }

    return 0;
}