#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(struct Observer*, char*);
} Observer;

typedef struct Subject {
    Observer* observers[10];
    int count;
    void (*attach)(struct Subject*, Observer*);
    void (*detach)(struct Subject*, Observer*);
    void (*notify)(struct Subject*, char*);
} Subject;

void Subject_attach(Subject* subject, Observer* observer) {
    subject->observers[subject->count++] = observer;
}

void Subject_detach(Subject* subject, Observer* observer) {
    for (int i = 0; i < subject->count; i++) {
        if (subject->observers[i] == observer) {
            for (int j = i; j < subject->count - 1; j++) {
                subject->observers[j] = subject->observers[j + 1];
            }
            subject->count--;
            break;
        }
    }
}

void Subject_notify(Subject* subject, char* message) {
    for (int i = 0; i < subject->count; i++) {
        subject->observers[i]->update(subject->observers[i], message);
    }
}

void Observer_update(Observer* observer, char* message) {
    printf("Message received: %s\n", message);
}

int main() {
    srand(time(NULL));
    Subject* subject = (Subject*)malloc(sizeof(Subject));
    subject->count = 0;
    subject->attach = Subject_attach;
    subject->detach = Subject_detach;
    subject->notify = Subject_notify;

    Observer* observer1 = (Observer*)malloc(sizeof(Observer));
    observer1->update = Observer_update;

    Observer* observer2 = (Observer*)malloc(sizeof(Observer));
    observer2->update = Observer_update;

    subject->attach(subject, observer1);
    subject->attach(subject, observer2);

    char* message = (char*)malloc(100 * sizeof(char));
    sprintf(message, "Message %d", rand() % 100);

    subject->notify(subject, message);

    subject->detach(subject, observer1);

    subject->notify(subject, message);

    free(subject);
    free(observer1);
    free(observer2);
    free(message);

    return 0;
}