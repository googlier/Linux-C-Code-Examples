#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Observer Design Pattern
typedef struct Observer Observer;
typedef struct Subject Subject;

struct Observer {
    void (*update)(Observer*, int);
    Observer* next;
};

struct Subject {
    int value;
    Observer* observers;
};

void notify(Subject* subject) {
    Observer* observer = subject->observers;
    while (observer != NULL) {
        observer->update(observer, subject->value);
        observer = observer->next;
    }
}

void add_observer(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void update_observer(Observer* observer, int value) {
    printf("Observer received value: %d\n", value);
}

int main() {
    srand(time(NULL));

    Subject subject = {0, NULL};
    Observer observer1 = {update_observer, NULL};
    Observer observer2 = {update_observer, NULL};

    add_observer(&subject, &observer1);
    add_observer(&subject, &observer2);

    subject.value = getInstance()->value;
    notify(&subject);

    return 0;
}