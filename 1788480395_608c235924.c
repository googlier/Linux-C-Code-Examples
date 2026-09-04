#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(struct Observer*);
} Observer;

typedef struct Subject {
    Observer* observers[10];
    int count;
    void (*attach)(struct Subject*, Observer*);
    void (*detach)(struct Subject*, Observer*);
    void (*notify)(struct Subject*);
} Subject;

void attach(Subject* s, Observer* o) {
    s->observers[s->count++] = o;
}

void detach(Subject* s, Observer* o) {
    int i;
    for (i = 0; i < s->count; i++) {
        if (s->observers[i] == o) {
            s->observers[i] = s->observers[s->count - 1];
            s->count--;
            break;
        }
    }
}

void notify(Subject* s) {
    int i;
    for (i = 0; i < s->count; i++) {
        s->observers[i]->update(s->observers[i]);
    }
}

void update(Observer* o) {
    Singleton* instance = getInstance();
    printf("Observer updated with value: %d\n", instance->value);
}

int main() {
    srand(time(NULL));

    Subject s;
    s.count = 0;
    s.attach = attach;
    s.detach = detach;
    s.notify = notify;

    Observer o;
    o.update = update;

    s.attach(&s, &o);
    s.notify(&s);

    return 0;
}