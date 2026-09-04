#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer pattern implementation
typedef struct Observer {
    void (*update)(struct Observer*);
    struct Observer* next;
} Observer;

typedef struct Subject {
    Observer* observers;
    void (*attach)(struct Subject*, Observer*);
    void (*detach)(struct Subject*, Observer*);
    void (*notify)(struct Subject*);
} Subject;

void attach(Subject* s, Observer* o) {
    o->next = s->observers;
    s->observers = o;
}

void detach(Subject* s, Observer* o) {
    Observer* current = s->observers;
    Observer* prev = NULL;
    while (current) {
        if (current == o) {
            if (prev) prev->next = o->next;
            else s->observers = o->next;
            break;
        }
        prev = current;
        current = current->next;
    }
}

void notify(Subject* s) {
    Observer* current = s->observers;
    while (current) {
        current->update(current);
        current = current->next;
    }
}

void update(Observer* o) {
    printf("Observer updated\n");
}

int main() {
    srand(time(NULL));

    Subject subject;
    subject.attach = attach;
    subject.detach = detach;
    subject.notify = notify;

    Observer observer1;
    observer1.update = update;

    Observer observer2;
    observer2.update = update;

    subject.attach(&subject, &observer1);
    subject.attach(&subject, &observer2);

    subject.notify(&subject);

    subject.detach(&subject, &observer1);

    subject.notify(&subject);

    return 0;
}