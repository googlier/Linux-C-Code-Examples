#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 10

// Observer Pattern
typedef struct Observer {
    void (*update)(struct Observer*);
} Observer;

typedef struct Subject {
    int data;
    Observer* observers[MAX_SIZE];
    int count;
    void (*addObserver)(struct Subject*, Observer*);
    void (*removeObserver)(struct Subject*, Observer*);
    void (*notifyObservers)(struct Subject*);
} Subject;

void subject_addObserver(Subject* s, Observer* o) {
    s->observers[s->count++] = o;
}

void subject_removeObserver(Subject* s, Observer* o) {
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

void subject_notifyObservers(Subject* s) {
    for (int i = 0; i < s->count; i++) {
        s->observers[i]->update(s->observers[i]);
    }
}

void observer_update(Observer* o) {
    Subject* s = (Subject*)o;
    printf("Data updated to: %d\n", s->data);
}

int main() {
    srand(time(0));
    Subject subject = {0, {NULL}, 0, subject_addObserver, subject_removeObserver, subject_notifyObservers};
    Observer observer = {observer_update};

    subject.addObserver(&subject, &observer);

    for (int i = 0; i < 5; i++) {
        subject.data = rand() % 100;
        subject.notifyObservers(&subject);
    }

    return 0;
}