#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Observer Pattern
typedef struct Observer {
    void (*update)(struct Observer*, int);
} Observer;

typedef struct Subject {
    Observer* observers[MAX];
    int count;
    int value;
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
    for (int i = 0; i < s->count; i++) {
        s->observers[i]->update(s->observers[i], s->value);
    }
}

void update(Observer* o, int value) {
    printf("Value updated to: %d\n", value);
}

int main() {
    srand(time(NULL));

    Subject s = {0};
    Observer o = {update};

    attach(&s, &o);

    for (int i = 0; i < 10; i++) {
        s.value = rand() % 100;
        notify(&s);
    }

    return 0;
}