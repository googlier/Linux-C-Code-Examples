#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern

// Subject
typedef struct Subject {
    int state;
    void (*updateState)(struct Subject*, int);
    void (*notify)(struct Subject*);
    struct Observer* observers;
    int observerCount;
} Subject;

void subjectUpdateState(Subject* subject, int newState) {
    subject->state = newState;
    subject->notify(subject);
}

void subjectNotify(Subject* subject) {
    for (int i = 0; i < subject->observerCount; i++) {
        subject->observers[i]->update(subject->observers[i], subject->state);
    }
}

Subject* createSubject() {
    Subject* subject = (Subject*)malloc(sizeof(Subject));
    subject->state = 0;
    subject->updateState = subjectUpdateState;
    subject->notify = subjectNotify;
    subject->observers = (Observer*)malloc(sizeof(Observer) * 10);
    subject->observerCount = 0;
    return subject;
}

// Observer
typedef struct Observer {
    void (*update)(struct Observer*, int);
} Observer;

void observerUpdate(Observer* observer, int state) {
    printf("Observer received state: %d\n", state);
}

Observer* createObserver() {
    Observer* observer = (Observer*)malloc(sizeof(Observer));
    observer->update = observerUpdate;
    return observer;
}

// Main
int main() {
    srand(time(0));

    Subject* subject = createSubject();
    Observer* observer1 = createObserver();
    Observer* observer2 = createObserver();

    subject->observers[subject->observerCount++] = observer1;
    subject->observers[subject->observerCount++] = observer2;

    subject->updateState(subject, rand() % 100);
    subject->updateState(subject, rand() % 100);

    free(subject->observers);
    free(subject);
    free(observer1);
    free(observer2);

    return 0;
}