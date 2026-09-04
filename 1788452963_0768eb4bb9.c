#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer pattern
typedef struct Observer {
    struct Observer* next;
    void (*update)(struct Observer*, int);
} Observer;

typedef struct Subject {
    Observer* observers;
    void (*addObserver)(struct Subject*, Observer*);
    void (*removeObserver)(struct Subject*, Observer*);
    void (*notify)(struct Subject*);
} Subject;

void add_observer(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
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
            break;
        }
        prev = current;
        current = current->next;
    }
}

void notify_observers(Subject* subject) {
    Observer* current = subject->observers;
    while (current != NULL) {
        current->update(current, time(NULL));
        current = current->next;
    }
}

// Subject implementation
Subject subject = {NULL, add_observer, remove_observer, notify_observers};

// Observer implementation
void update_observer(Observer* observer, int data) {
    printf("Observer updated at: %s\n", ctime((const time_t*)&data));
}

Observer observer = {NULL, update_observer};

int main() {
    // Register observer
    add_observer(&subject, &observer);

    // Notify observers
    notify_observers(&subject);

    // Unregister observer
    remove_observer(&subject, &observer);

    return 0;
}