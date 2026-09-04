#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Observer Pattern
typedef struct Observer Observer;
typedef struct Subject Subject;

struct Observer {
    Observer* next;
    void (*update)(Subject*);
};

struct Subject {
    Observer* observers;
    int data;
};

void attach(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void detach(Subject* subject, Observer* observer) {
    Observer* current = subject->observers;
    Observer* prev = NULL;
    while (current != NULL) {
        if (current == observer) {
            if (prev == NULL) {
                subject->observers = current->next;
            } else {
                prev->next = current->next;
            }
            break;
        }
        prev = current;
        current = current->next;
    }
}

void notify(Subject* subject) {
    Observer* current = subject->observers;
    while (current != NULL) {
        current->update(subject);
        current = current->next;
    }
}

void update(Subject* subject) {
    printf("Data updated: %d\n", subject->data);
}

int main() {
    srand(time(NULL));

    Subject* subject = (Subject*)malloc(sizeof(Subject));
    subject->observers = NULL;
    subject->data = 0;

    Observer* observer1 = (Observer*)malloc(sizeof(Observer));
    observer1->next = NULL;
    observer1->update = update;

    Observer* observer2 = (Observer*)malloc(sizeof(Observer));
    observer2->next = NULL;
    observer2->update = update;

    attach(subject, observer1);
    attach(subject, observer2);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        subject->data = rand() % 100;
        notify(subject);
        sleep(1);
    }

    detach(subject, observer1);
    detach(subject, observer2);

    free(subject);
    free(observer1);
    free(observer2);

    return 0;
}