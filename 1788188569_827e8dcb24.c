#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(int);
} Observer;

typedef struct Subject {
    int data;
    Observer* observers;
    int numObservers;
    int capacity;
    void (*attach)(Subject*, Observer*);
    void (*detach)(Subject*, Observer*);
    void (*notify)(Subject*);
} Subject;

void attach(Subject* s, Observer* o) {
    if (s->numObservers == s->capacity) {
        s->capacity = s->capacity == 0 ? 1 : s->capacity * 2;
        s->observers = realloc(s->observers, s->capacity * sizeof(Observer));
    }
    s->observers[s->numObservers++] = *o;
}

void detach(Subject* s, Observer* o) {
    for (int i = 0; i < s->numObservers; i++) {
        if (s->observers[i].update == o->update) {
            for (int j = i; j < s->numObservers - 1; j++) {
                s->observers[j] = s->observers[j + 1];
            }
            s->numObservers--;
            break;
        }
    }
}

void notify(Subject* s) {
    for (int i = 0; i < s->numObservers; i++) {
        s->observers[i].update(s->data);
    }
}

void updateObserver(int data) {
    printf("Data updated: %d\n", data);
}

int main() {
    srand(time(NULL));
    Subject subject = {0, NULL, 0, 0, attach, detach, notify};
    Observer observer = {updateObserver};

    attach(&subject, &observer);

    for (int i = 0; i < 5; i++) {
        subject.data = rand() % 100;
        subject.notify(&subject);
    }

    detach(&subject, &observer);

    return 0;
}