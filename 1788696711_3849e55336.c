#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
struct Observer {
    void (*update)(struct Observer*, int);
};

void notifyObservers(struct Observer *observers, int value, int count) {
    for (int i = 0; i < count; i++) {
        observers[i].update(&observers[i], value);
    }
}

// Concrete Observer
struct ConcreteObserver {
    struct Observer observer;
    int *data;
};

void updateConcreteObserver(struct ConcreteObserver *observer, int value) {
    observer->data = realloc(observer->data, sizeof(int) * (observer->data ? observer->data[0] + 1 : 1));
    observer->data[observer->data[0]++] = value;
}

// Subject
struct Subject {
    struct Observer *observers;
    int observerCount;
    int value;
};

void attachObserver(struct Subject *subject, struct Observer *observer) {
    subject->observers = realloc(subject->observers, sizeof(struct Observer) * (subject->observerCount + 1));
    subject->observers[subject->observerCount++] = *observer;
}

void setValue(struct Subject *subject, int value) {
    subject->value = value;
    notifyObservers(subject->observers, value, subject->observerCount);
}

int main() {
    srand(time(NULL));

    struct Subject subject;
    subject.observers = NULL;
    subject.observerCount = 0;

    struct ConcreteObserver observer1;
    observer1.observer.update = updateConcreteObserver;
    observer1.data = NULL;

    struct ConcreteObserver observer2;
    observer2.observer.update = updateConcreteObserver;
    observer2.data = NULL;

    attachObserver(&subject, &observer1.observer);
    attachObserver(&subject, &observer2.observer);

    for (int i = 0; i < 10; i++) {
        setValue(&subject, rand() % 100);
        printf("Subject value: %d\n", subject.value);
        printf("Observer1 data: ");
        for (int j = 1; j <= observer1.data[0]; j++) {
            printf("%d ", observer1.data[j]);
        }
        printf("\nObserver2 data: ");
        for (int j = 1; j <= observer2.data[0]; j++) {
            printf("%d ", observer2.data[j]);
        }
        printf("\n");
    }

    for (int i = 0; i < observer1.data[0]; i++) {
        free(observer1.data);
        observer1.data = NULL;
    }
    for (int i = 0; i < observer2.data[0]; i++) {
        free(observer2.data);
        observer2.data = NULL;
    }
    free(subject.observers);
    subject.observers = NULL;

    return 0;
}