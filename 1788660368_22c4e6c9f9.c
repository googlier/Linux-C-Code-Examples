#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define SingletonClass(Type) \
    typedef struct Type##SingletonStruct { \
        Type *instance; \
    } Type##Singleton; \
    Type##Singleton *Type##GetSingleton() { \
        static Type##Singleton *singleton = NULL; \
        if (singleton == NULL) { \
            singleton = (Type##Singleton *)malloc(sizeof(Type##Singleton)); \
            singleton->instance = NULL; \
        } \
        if (singleton->instance == NULL) { \
            singleton->instance = (Type *)malloc(sizeof(Type)); \
            // Constructor code here \
        } \
        return singleton; \
    }

// Observer Pattern
typedef struct ObserverStruct {
    void (*update)(void *data);
    struct ObserverStruct *next;
} Observer;

typedef struct SubjectStruct {
    Observer *observers;
} Subject;

void SubjectAttach(Subject *subject, Observer *observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void SubjectNotify(Subject *subject, void *data) {
    Observer *observer = subject->observers;
    while (observer != NULL) {
        observer->update(data);
        observer = observer->next;
    }
}

void ObserverUpdate(void *data) {
    printf("Data received: %d\n", *(int *)data);
}

int main() {
    srand(time(NULL));

    SingletonClass(Data)

    DataSingleton *dataSingleton = DataGetSingleton();
    dataSingleton->instance = (Data *)malloc(sizeof(Data));

    Subject subject;
    subject.observers = NULL;

    Observer observer;
    observer.update = ObserverUpdate;

    SubjectAttach(&subject, &observer);

    int data = rand() % 100;
    SubjectNotify(&subject, &data);

    free(dataSingleton->instance);
    free(dataSingleton);
    free(&observer);

    return 0;
}