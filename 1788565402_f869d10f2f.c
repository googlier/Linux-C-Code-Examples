#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Observer Pattern
typedef struct Observer {
    struct Observer* next;
    void (*update)(struct Observer*);
} Observer;

typedef struct Subject {
    Observer* observers;
    int data;
    void (*attach)(struct Subject*, struct Observer*);
    void (*detach)(struct Subject*, struct Observer*);
    void (*notify)(struct Subject*);
} Subject;

void observer_update(Observer* observer) {
    printf("Observer: Received data: %d\n", observer->subject->data);
}

void subject_attach(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    observer->subject = subject;
    subject->observers = observer;
}

void subject_detach(Subject* subject, Observer* observer) {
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

void subject_notify(Subject* subject) {
    Observer* current = subject->observers;
    while (current != NULL) {
        current->update(current);
        current = current->next;
    }
}

// Singleton Pattern
Subject* get_subject() {
    static Subject subject = {NULL, 0, subject_attach, subject_detach, subject_notify};
    return &subject;
}

int main() {
    srand(time(NULL));
    Subject* subject = get_subject();
    Observer observers[MAX_NUM];
    for (int i = 0; i < MAX_NUM; i++) {
        observers[i].update = observer_update;
        subject_attach(subject, &observers[i]);
    }

    for (int i = 0; i < 10; i++) {
        subject->data = rand() % MAX_NUM;
        subject_notify(subject);
    }

    return 0;
}