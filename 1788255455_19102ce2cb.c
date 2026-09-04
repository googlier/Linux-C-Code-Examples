#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
#define MAX_OBSERVERS 5

typedef struct Observer {
    int id;
    struct Observer* next;
} Observer;

typedef struct Subject {
    int data;
    Observer* observers[MAX_OBSERVERS];
    int observer_count;
} Subject;

Subject* create_subject() {
    Subject* subject = (Subject*)malloc(sizeof(Subject));
    subject->data = 0;
    subject->observer_count = 0;
    return subject;
}

Observer* create_observer(int id) {
    Observer* observer = (Observer*)malloc(sizeof(Observer));
    observer->id = id;
    observer->next = NULL;
    return observer;
}

void attach_observer(Subject* subject, Observer* observer) {
    if (subject->observer_count < MAX_OBSERVERS) {
        subject->observers[subject->observer_count++] = observer;
    }
}

void detach_observer(Subject* subject, Observer* observer) {
    for (int i = 0; i < subject->observer_count; i++) {
        if (subject->observers[i] == observer) {
            for (int j = i; j < subject->observer_count - 1; j++) {
                subject->observers[j] = subject->observers[j + 1];
            }
            subject->observer_count--;
            break;
        }
    }
}

void notify_observers(Subject* subject) {
    for (int i = 0; i < subject->observer_count; i++) {
        printf("Observer %d received data: %d\n", subject->observers[i]->id, subject->data);
    }
}

void update_subject(Subject* subject, int data) {
    subject->data = data;
    notify_observers(subject);
}

int main() {
    srand(time(NULL));
    Subject* subject = create_subject();
    Observer* observers[MAX_OBSERVERS];
    for (int i = 0; i < MAX_OBSERVERS; i++) {
        observers[i] = create_observer(i);
        attach_observer(subject, observers[i]);
    }

    for (int i = 0; i < 5; i++) {
        update_subject(subject, rand() % 100);
        sleep(1);
    }

    for (int i = 0; i < MAX_OBSERVERS; i++) {
        detach_observer(subject, observers[i]);
        free(observers[i]);
    }
    free(subject);

    return 0;
}