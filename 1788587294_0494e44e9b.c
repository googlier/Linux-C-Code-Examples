#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int value;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Observer Design Pattern
struct Observer {
    void (*update)(int);
};

struct Subject {
    int value;
    struct Observer* observers;
    int observerCount;
};

void addObserver(struct Subject* subject, struct Observer* observer) {
    subject->observers[subject->observerCount++] = observer;
}

void notifyObservers(struct Subject* subject) {
    for (int i = 0; i < subject->observerCount; i++) {
        subject->observers[i]->update(subject->value);
    }
}

void updateValue(struct Subject* subject, int value) {
    subject->value = value;
    notifyObservers(subject);
}

int main() {
    srand(time(NULL));

    struct Singleton* singleton = getInstance();
    struct Subject subject = {0, NULL, 0};
    subject.observers = (struct Observer*)malloc(sizeof(struct Observer) * 2);
    addObserver(&subject, (struct Observer){.update = (void (*)(int))printf});
    addObserver(&subject, (struct Observer){.update = (void (*)(int))printf});

    updateValue(&subject, singleton->value);

    free(subject.observers);

    return 0;
}