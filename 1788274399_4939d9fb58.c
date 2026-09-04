#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(struct Observer*, int);
    struct Observer* next;
} Observer;

typedef struct Subject {
    int value;
    Observer* observers;
} Subject;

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
        current->update(current, subject->value);
        current = current->next;
    }
}

void update_observer(Observer* observer, int value) {
    printf("Observer received value: %d\n", value);
}

// Problem: Implement a simple counter that notifies observers when the counter reaches a multiple of 5

int main() {
    srand(time(NULL));
    Subject counter = {0, NULL};
    Observer observers[5];

    for (int i = 0; i < 5; i++) {
        observers[i].update = update_observer;
        observers[i].next = NULL;
        attach(&counter, &observers[i]);
    }

    for (int i = 0; i < 10; i++) {
        counter.value = rand() % 20;
        if (counter.value % 5 == 0) {
            notify(&counter);
        }
    }

    for (int i = 0; i < 5; i++) {
        detach(&counter, &observers[i]);
    }

    return 0;
}