#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer pattern implementation

typedef struct Observer {
    void (*update)(struct Observer*, int);
    struct Observer* next;
} Observer;

typedef struct Subject {
    int value;
    Observer* observers;
} Subject;

void add_observer(Subject* subject, Observer* observer) {
    if (subject->observers == NULL) {
        subject->observers = observer;
    } else {
        Observer* temp = subject->observers;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = observer;
    }
}

void remove_observer(Subject* subject, Observer* observer) {
    Observer* current = subject->observers;
    Observer* prev = NULL;
    while (current != NULL) {
        if (current == observer) {
            if (prev == NULL) {
                subject->observers = current->next;
            } else {
                prev->next = current->next;
            }
            free(observer);
            return;
        }
        prev = current;
        current = current->next;
    }
}

void notify_observers(Subject* subject) {
    Observer* observer = subject->observers;
    while (observer != NULL) {
        observer->update(observer, subject->value);
        observer = observer->next;
    }
}

void update_observer(Observer* observer, int value) {
    printf("Observer received value: %d\n", value);
}

int main() {
    srand(time(NULL));

    Subject* subject = malloc(sizeof(Subject));
    subject->value = 0;
    subject->observers = NULL;

    Observer* observer1 = malloc(sizeof(Observer));
    observer1->update = update_observer;
    observer1->next = NULL;

    Observer* observer2 = malloc(sizeof(Observer));
    observer2->update = update_observer;
    observer2->next = NULL;

    add_observer(subject, observer1);
    add_observer(subject, observer2);

    for (int i = 0; i < 5; i++) {
        subject->value = rand() % 100;
        notify_observers(subject);
        sleep(1);
    }

    remove_observer(subject, observer1);
    remove_observer(subject, observer2);

    free(subject);
    free(observer1);
    free(observer2);

    return 0;
}