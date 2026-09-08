#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton design pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Observer design pattern
typedef struct Observer {
    struct Observer* next;
    void (*update)(int);
} Observer;

typedef struct Subject {
    Observer* head;
    void (*attach)(Observer*);
    void (*detach)(Observer*);
    void (*notify)(int);
} Subject;

void subjectAttach(Subject* subject, Observer* observer) {
    observer->next = subject->head;
    subject->head = observer;
}

void subjectDetach(Subject* subject, Observer* observer) {
    Observer* current = subject->head;
    Observer* prev = NULL;
    while (current != NULL) {
        if (current == observer) {
            if (prev == NULL) {
                subject->head = current->next;
            } else {
                prev->next = current->next;
            }
            break;
        }
        prev = current;
        current = current->next;
    }
}

void subjectNotify(Subject* subject, int value) {
    Observer* current = subject->head;
    while (current != NULL) {
        current->update(value);
        current = current->next;
    }
}

void observerUpdate(int value) {
    printf("Observer received: %d\n", value);
}

int main() {
    srand(time(NULL));

    Subject subject = {NULL, subjectAttach, subjectDetach, subjectNotify};
    Observer observer1 = {NULL, observerUpdate};
    Observer observer2 = {NULL, observerUpdate};

    subjectAttach(&subject, &observer1);
    subjectAttach(&subject, &observer2);

    int value = getInstance()->data;
    subjectNotify(&subject, value);

    subjectDetach(&subject, &observer1);

    value = getInstance()->data;
    subjectNotify(&subject, value);

    return 0;
}