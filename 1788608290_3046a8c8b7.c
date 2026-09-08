#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer Observer;
typedef struct Subject Subject;

struct Observer {
    void (*update)(void*);
    Observer* next;
};

struct Subject {
    int state;
    Observer* observers;
};

void add_observer(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void notify_observers(Subject* subject) {
    Observer* current = subject->observers;
    while (current != NULL) {
        current->update(subject);
        current = current->next;
    }
}

void set_state(Subject* subject, int state) {
    subject->state = state;
    notify_observers(subject);
}

void update_observer(void* observer) {
    printf("Observer updated with state: %d\n", *(int*)observer);
}

int main() {
    srand(time(NULL));
    Subject subject = {0, NULL};
    int observer_state = 0;

    Observer observer1 = {update_observer, NULL};
    Observer observer2 = {update_observer, NULL};

    add_observer(&subject, &observer1);
    add_observer(&subject, &observer2);

    while (1) {
        int new_state = rand() % 100;
        set_state(&subject, new_state);
        printf("New state set: %d\n", new_state);
        sleep(1);
    }

    return 0;
}