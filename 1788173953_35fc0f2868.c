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

// Factory Method Design Pattern
typedef struct {
    void (*create)(void);
} Factory;

void createProductA(void) {
    printf("Product A created\n");
}

void createProductB(void) {
    printf("Product B created\n");
}

Factory factories[2] = {{createProductA}, {createProductB}};

void* createProduct(int type) {
    return factories[type].create();
}

// Observer Design Pattern
typedef struct Observer Observer;
typedef struct Subject Subject;

typedef void (*UpdateFunction)(Observer*, void*);

struct Observer {
    UpdateFunction update;
    void* context;
};

struct Subject {
    Observer* observers[10];
    int count;
    void (*notify)(Subject*);
};

void attach(Subject* subject, Observer* observer) {
    subject->observers[subject->count++] = observer;
}

void detach(Subject* subject, Observer* observer) {
    for (int i = 0; i < subject->count; i++) {
        if (subject->observers[i] == observer) {
            subject->observers[i] = subject->observers[--subject->count];
            break;
        }
    }
}

void notify(Subject* subject) {
    for (int i = 0; i < subject->count; i++) {
        subject->observers[i]->update(subject->observers[i], subject);
    }
}

void update(Observer* observer, void* context) {
    printf("Observer updated\n");
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    int type = rand() % 2;
    createProduct(type);

    Subject subject;
    subject.count = 0;
    subject.notify = notify;

    Observer observer;
    observer.update = update;
    observer.context = NULL;

    attach(&subject, &observer);
    notify(&subject);

    return 0;
}