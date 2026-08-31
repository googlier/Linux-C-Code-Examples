```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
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

// Observer Design Pattern
typedef struct Observer {
    int (*update)(struct Observer*, int);
    struct Observer* next;
} Observer;

typedef struct Subject {
    int value;
    Observer* observers;
} Subject;

void addObserver(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void notifyObservers(Subject* subject) {
    Observer* observer = subject->observers;
    while (observer != NULL) {
        observer->update(observer, subject->value);
        observer = observer->next;
    }
}

int updateObserver(Observer* observer, int value) {
    printf("Observer updated with value: %d\n", value);
    return 0;
}

// Main function
int main() {
    srand(time(NULL));
    Subject subject;
    subject.value = 0;
    subject.observers = NULL;

    Observer observer1 = { updateObserver, NULL };
    Observer observer2 = { updateObserver, NULL };

    addObserver(&subject, &observer1);
    addObserver(&subject, &observer2);

    subject.value = rand() % 100;
    notifyObservers(&subject);

    return 0;
}
```