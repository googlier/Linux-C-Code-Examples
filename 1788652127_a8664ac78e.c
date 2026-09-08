#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer Observer;
typedef struct Subject Subject;

struct Observer {
    void (*update)(Observer *, int);
    Observer *next;
};

struct Subject {
    int state;
    Observer *observers;
};

void subjectAttach(Subject *subject, Observer *observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void subjectDetach(Subject *subject, Observer *observer) {
    Observer *prev = NULL;
    Observer *current = subject->observers;

    while (current != NULL) {
        if (current == observer) {
            if (prev == NULL) {
                subject->observers = current->next;
            } else {
                prev->next = current->next;
            }
            return;
        }
        prev = current;
        current = current->next;
    }
}

void subjectNotify(Subject *subject) {
    Observer *observer = subject->observers;
    while (observer != NULL) {
        observer->update(observer, subject->state);
        observer = observer->next;
    }
}

void observerUpdate(Observer *observer, int state) {
    printf("Observer got notification: %d\n", state);
}

int main() {
    srand(time(NULL));

    Subject *subject = malloc(sizeof(Subject));
    subject->state = 0;
    subject->observers = NULL;

    Observer *observer1 = malloc(sizeof(Observer));
    observer1->update = observerUpdate;
    observer1->next = NULL;

    Observer *observer2 = malloc(sizeof(Observer));
    observer2->update = observerUpdate;
    observer2->next = NULL;

    subjectAttach(subject, observer1);
    subjectAttach(subject, observer2);

    for (int i = 0; i < 5; i++) {
        subject->state = rand() % 100;
        subjectNotify(subject);
        sleep(1);
    }

    subjectDetach(subject, observer1);
    subjectDetach(subject, observer2);

    free(subject);
    free(observer1);
    free(observer2);

    return 0;
}