#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Observer pattern implementation
typedef struct Observer {
    int (*update)(int);
    struct Observer* next;
} Observer;

typedef struct Subject {
    int value;
    Observer* observers;
} Subject;

void Subject_attach(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void Subject_detach(Subject* subject, Observer* observer) {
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

void Subject_notify(Subject* subject) {
    Observer* current = subject->observers;
    while (current != NULL) {
        current->update(subject->value);
        current = current->next;
    }
}

// Concrete observer
int ConcreteObserver_update(int value) {
    printf("Observer received value: %d\n", value);
    return 0;
}

// Concrete subject
int main() {
    srand(time(NULL));

    Subject subject = {0, NULL};
    Observer observers[MAX_NUM];
    for (int i = 0; i < MAX_NUM; i++) {
        observers[i].update = ConcreteObserver_update;
        Subject_attach(&subject, &observers[i]);
    }

    for (int i = 0; i < 10; i++) {
        subject.value = rand() % 100;
        Subject_notify(&subject);
        sleep(1);
    }

    for (int i = 0; i < MAX_NUM; i++) {
        Subject_detach(&subject, &observers[i]);
    }

    return 0;
}