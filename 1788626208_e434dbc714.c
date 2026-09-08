#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    struct Observer *next;
    void (*update)(int);
} Observer;

typedef struct Subject {
    int data;
    Observer *observers;
} Subject;

void subjectAttach(Subject *s, Observer *o) {
    o->next = s->observers;
    s->observers = o;
}

void subjectDetach(Subject *s, Observer *o) {
    Observer *current = s->observers;
    Observer *prev = NULL;
    while (current) {
        if (current == o) {
            if (prev) {
                prev->next = current->next;
            } else {
                s->observers = current->next;
            }
            free(o);
            return;
        }
        prev = current;
        current = current->next;
    }
}

void subjectNotify(Subject *s) {
    Observer *current = s->observers;
    while (current) {
        current->update(s->data);
        current = current->next;
    }
}

void observerUpdate(int data) {
    printf("Received data: %d\n", data);
}

int main() {
    srand(time(NULL));
    Subject subject;
    subject.data = 0;
    subject.observers = NULL;

    Observer o1;
    Observer o2;
    Observer o3;

    o1.update = observerUpdate;
    o2.update = observerUpdate;
    o3.update = observerUpdate;

    subjectAttach(&subject, &o1);
    subjectAttach(&subject, &o2);
    subjectAttach(&subject, &o3);

    for (int i = 0; i < 5; i++) {
        subject.data = rand() % 100;
        subjectNotify(&subject);
        usleep(100000);
    }

    subjectDetach(&subject, &o1);
    subjectDetach(&subject, &o2);
    subjectDetach(&subject, &o3);

    return 0;
}