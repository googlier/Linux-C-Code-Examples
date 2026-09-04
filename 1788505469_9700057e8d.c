#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(int);
} Observer;

typedef struct Subject {
    Observer* observers[10];
    int observerCount;
    void (*attach)(struct Subject*, Observer*);
    void (*detach)(struct Subject*, Observer*);
    void (*notify)(struct Subject*);
} Subject;

void Subject_attach(Subject* s, Observer* o) {
    s->observers[s->observerCount++] = o;
}

void Subject_detach(Subject* s, Observer* o) {
    for (int i = 0; i < s->observerCount; i++) {
        if (s->observers[i] == o) {
            for (int j = i; j < s->observerCount - 1; j++) {
                s->observers[j] = s->observers[j + 1];
            }
            s->observerCount--;
            break;
        }
    }
}

void Subject_notify(Subject* s) {
    for (int i = 0; i < s->observerCount; i++) {
        s->observers[i]->update(rand() % 100);
    }
}

void Observer_update(Observer* o, int value) {
    printf("Received update: %d\n", value);
}

int main() {
    srand(time(0));
    Subject subject;
    Observer observers[5];

    subject.attach = Subject_attach;
    subject.detach = Subject_detach;
    subject.notify = Subject_notify;

    for (int i = 0; i < 5; i++) {
        observers[i].update = Observer_update;
        subject.attach(&subject, &observers[i]);
    }

    for (int i = 0; i < 5; i++) {
        subject.notify(&subject);
    }

    return 0;
}