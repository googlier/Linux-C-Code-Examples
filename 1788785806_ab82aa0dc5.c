#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Observer Pattern
typedef struct Observer {
    int id;
    struct Observer *next;
} Observer;

typedef struct Subject {
    int data;
    Observer *observers;
} Subject;

void updateObservers(Subject *subject) {
    Observer *current = subject->observers;
    while (current != NULL) {
        printf("Observer %d received data: %d\n", current->id, subject->data);
        current = current->next;
    }
}

void addObserver(Subject *subject, Observer *observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void removeObserver(Subject *subject, Observer *observer) {
    if (subject->observers == observer) {
        subject->observers = observer->next;
        free(observer);
        return;
    }
    Observer *current = subject->observers;
    while (current->next != observer) {
        current = current->next;
    }
    current->next = observer->next;
    free(observer);
}

void setSubjectData(Subject *subject, int data) {
    subject->data = data;
    updateObservers(subject);
}

int main() {
    srand(time(0));
    Subject subject = {rand() % 100, NULL};
    Observer obs1 = {1, NULL};
    Observer obs2 = {2, NULL};
    addObserver(&subject, &obs1);
    addObserver(&subject, &obs2);
    printf("Initial data: %d\n", subject.data);
    for (int i = 0; i < 5; i++) {
        setSubjectData(&subject, rand() % 100);
    }
    removeObserver(&subject, &obs1);
    setSubjectData(&subject, rand() % 100);
    return 0;
}