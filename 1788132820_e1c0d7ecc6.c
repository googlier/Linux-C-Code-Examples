```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(void*, int);
    struct Observer* next;
} Observer;

typedef struct Subject {
    int state;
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
        current->update(current, subject->state);
        current = current->next;
    }
}

void update_observer(void* context, int state) {
    printf("Observer received state: %d\n", state);
}

int main() {
    srand(time(NULL));

    Subject subject = {0, NULL};
    Observer observer = {update_observer, NULL};

    attach(&subject, &observer);

    for (int i = 0; i < 10; i++) {
        subject.state = rand() % 100;
        notify(&subject);
        sleep(1);
    }

    detach(&subject, &observer);

    return 0;
}
```