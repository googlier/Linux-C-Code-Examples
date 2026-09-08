#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
int instance_count = 0;

int* SingletonGetInstance() {
    static int instance[MAX_INSTANCES];
    if (instance_count < MAX_INSTANCES) {
        instance_count++;
        for (int i = 0; i < MAX_INSTANCES; i++) {
            instance[i] = rand() % 100;
        }
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer Observer;
struct Observer {
    int (*update)(int);
    Observer* next;
};

void ObserverAttach(Observer** head, Observer* new_observer) {
    new_observer->next = *head;
    *head = new_observer;
}

int ObserverUpdate(int value) {
    printf("Observed value: %d\n", value);
    return 0;
}

// Subject Design Pattern
typedef struct Subject Subject;
struct Subject {
    Observer* observers;
};

void SubjectAttach(Subject* subject, Observer* observer) {
    ObserverAttach(&subject->observers, observer);
}

void SubjectNotify(Subject* subject) {
    Observer* current = subject->observers;
    while (current != NULL) {
        current->update(rand() % 100);
        current = current->next;
    }
}

int main() {
    srand(time(NULL));

    Subject subject = {NULL};
    Observer observer = {ObserverUpdate, NULL};

    SubjectAttach(&subject, &observer);

    for (int i = 0; i < 5; i++) {
        SubjectNotify(&subject);
    }

    return 0;
}