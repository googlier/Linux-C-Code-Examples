#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer Observer;
typedef struct Subject Subject;

struct Observer {
    void (*update)(Observer*, int);
    Observer* next;
};

struct Subject {
    int data;
    Observer* observers;
};

void Subject_attach(Subject* s, Observer* o) {
    o->next = s->observers;
    s->observers = o;
}

void Subject_setData(Subject* s, int data) {
    s->data = data;
    Observer* o = s->observers;
    while (o != NULL) {
        o->update(o, data);
        o = o->next;
    }
}

void Observer_update(Observer* o, int data) {
    printf("Data changed to: %d\n", data);
}

int main() {
    srand(time(NULL));
    Subject subject;
    subject.data = 0;
    subject.observers = NULL;

    Observer observer1;
    observer1.update = Observer_update;
    Observer observer2;
    observer2.update = Observer_update;

    Subject_attach(&subject, &observer1);
    Subject_attach(&subject, &observer2);

    Subject_setData(&subject, rand() % 100);
    Subject_setData(&subject, rand() % 100);

    return 0;
}