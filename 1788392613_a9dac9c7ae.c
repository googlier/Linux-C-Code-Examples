#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern

typedef struct Observer {
    void (*update)(void*);
} Observer;

typedef struct Subject {
    Observer* observers;
    int count;
    int value;
} Subject;

void subjectAttach(Subject* subject, Observer* observer) {
    subject->observers[subject->count++] = observer;
}

void subjectNotify(Subject* subject) {
    for (int i = 0; i < subject->count; i++) {
        subject->observers[i].update(subject);
    }
}

void observerUpdate(void* context) {
    Subject* subject = (Subject*)context;
    printf("Value updated: %d\n", subject->value);
}

int main() {
    srand(time(NULL));

    Subject subject = {NULL, 0, 0};
    Observer observer = {observerUpdate};

    subject.observers = (Observer*)malloc(10 * sizeof(Observer));
    subjectAttach(&subject, &observer);

    for (int i = 0; i < 5; i++) {
        subject.value = rand() % 100;
        subjectNotify(&subject);
    }

    free(subject.observers);

    return 0;
}