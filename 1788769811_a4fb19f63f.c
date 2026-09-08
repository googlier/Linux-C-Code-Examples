#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Pattern Implementation
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Method Pattern Implementation
typedef struct {
    int (*createInstance)();
} FactoryMethod;

FactoryMethod* createFactoryMethod(int (*createInstanceFunc)()) {
    FactoryMethod* factory = (FactoryMethod*)malloc(sizeof(FactoryMethod));
    factory->createInstance = createInstanceFunc;
    return factory;
}

int createSingletonInstance() {
    getInstance()->value = rand() % MAX;
    return getInstance()->value;
}

// Observer Pattern Implementation
typedef struct Observer Observer;
typedef struct Subject Subject;

typedef void (*UpdateFunc)(Subject*, Observer*);

struct Observer {
    UpdateFunc update;
};

struct Subject {
    int value;
    Observer* observers[MAX];
    int observerCount;
    UpdateFunc notify;
};

void addObserver(Subject* subject, Observer* observer) {
    subject->observers[subject->observerCount++] = observer;
}

void removeObserver(Subject* subject, Observer* observer) {
    for (int i = 0; i < subject->observerCount; i++) {
        if (subject->observers[i] == observer) {
            for (int j = i; j < subject->observerCount - 1; j++) {
                subject->observers[j] = subject->observers[j + 1];
            }
            subject->observerCount--;
            break;
        }
    }
}

void notifyObservers(Subject* subject) {
    for (int i = 0; i < subject->observerCount; i++) {
        subject->observers[i]->update(subject, subject->observers[i]);
    }
}

void update(Subject* subject, Observer* observer) {
    printf("Observer updated with value: %d\n", subject->value);
}

int main() {
    srand(time(0));

    FactoryMethod* factory = createFactoryMethod(createSingletonInstance);
    Singleton* instance = factory->createInstance();
    printf("Singleton value: %d\n", instance->value);

    Subject subject = {0, {0}, 0, notifyObservers};
    Observer observer = {update};

    addObserver(&subject, &observer);
    subject.value = rand() % MAX;
    notifyObservers(&subject);

    removeObserver(&subject, &observer);

    free(factory);

    return 0;
}