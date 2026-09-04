#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

static Singleton *instance = NULL;
static int instance_count = 0;

Singleton* getSingletonInstance() {
    if (instance == NULL && instance_count < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance_count++;
    }
    return instance;
}

void destroySingletonInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
        instance_count = 0;
    }
}

// Observer Pattern
typedef struct Observer Observer;
typedef struct Subject Subject;

struct Observer {
    void (*update)(void*);
    Observer* next;
};

struct Subject {
    void (*attach)(Subject*, Observer*);
    void (*detach)(Subject*, Observer*);
    void (*notify)(Subject*);
    Observer* observers;
};

void attach(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void detach(Subject* subject, Observer* observer) {
    Observer* current = subject->observers;
    Observer* previous = NULL;

    while (current != NULL) {
        if (current == observer) {
            if (previous == NULL) {
                subject->observers = current->next;
            } else {
                previous->next = current->next;
            }
            free(observer);
            return;
        }
        previous = current;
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

// Subject implementation
Subject subject = {
    .attach = attach,
    .detach = detach,
    .notify = notify,
    .observers = NULL
};

// Observer implementation
void update(void* subject) {
    Singleton* singleton = getSingletonInstance();
    printf("Observed data: %d\n", singleton->data);
}

int main() {
    srand(time(NULL));
    Observer* observer = (Observer*)malloc(sizeof(Observer));
    observer->update = update;

    subject.attach(&subject, observer);

    for (int i = 0; i < 5; i++) {
        getSingletonInstance();
        subject.notify(&subject);
        sleep(1);
    }

    destroySingletonInstance();
    free(observer);

    return 0;
}