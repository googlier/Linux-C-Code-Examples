#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer Observer;
typedef struct Subject Subject;

struct Observer {
    void (*update)(Observer*, int);
};

struct Subject {
    Observer* observers[10];
    int count;
    void (*attach)(Subject*, Observer*);
    void (*detach)(Subject*, Observer*);
    void (*notify)(Subject*);
};

void attach(Subject* s, Observer* o) {
    s->observers[s->count++] = o;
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
        s->observers[i]->update(s, rand() % 100);
    }
}

void update(Observer* o, int data) {
    printf("Data received: %d\n", data);
}

int main() {
    srand(time(NULL));

    Subject s;
    s.attach = attach;
    s.detach = detach;
    s.notify = notify;
    s.count = 0;

    Observer o1, o2;
    o1.update = update;
    o2.update = update;

    s.attach(&s, &o1);
    s.attach(&s, &o2);

    for (int i = 0; i < 5; i++) {
        s.notify(&s);
        sleep(1);
    }

    s.detach(&s, &o1);

    for (int i = 0; i < 5; i++) {
        s.notify(&s);
        sleep(1);
    }

    return 0;
}