```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*get_value)(void);
    void (*set_value)(int);
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0, NULL, NULL};
    if (instance.get_value == NULL) {
        instance.get_value = &instance.value;
        instance.set_value = &instance.value;
    }
    return &instance;
}

// Observer Design Pattern
typedef struct Observer {
    int value;
    struct Observer* next;
    void (*update)(struct Observer*);
} Observer;

void update_observer(Observer* observer, int new_value) {
    observer->value = new_value;
    printf("Observer updated to %d\n", observer->value);
}

// Subject Design Pattern
typedef struct Subject {
    Observer* observers;
} Subject;

void attach_observer(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void notify_observers(Subject* subject, int new_value) {
    Observer* observer = subject->observers;
    while (observer != NULL) {
        observer->update(observer, new_value);
        observer = observer->next;
    }
}

int main() {
    srand(time(NULL));
    Subject subject = {NULL};
    Observer observer = {0, NULL, update_observer};
    attach_observer(&subject, &observer);

    int random_value = rand() % 100;
    printf("Random value: %d\n", random_value);
    notify_observers(&subject, random_value);

    return 0;
}
```