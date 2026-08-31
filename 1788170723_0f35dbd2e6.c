#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define SingletonInstance(type) static type* GetInstance() { static type instance; return &instance; }

// Factory Method Pattern
typedef void (*ObjectFactory)();
ObjectFactory CreateObject = NULL;

// Observer Pattern
typedef void (*Callback)();
Callback callbacks[10];
int callback_count = 0;

void RegisterCallback(Callback cb) {
    callbacks[callback_count++] = cb;
}

void NotifyObservers() {
    for (int i = 0; i < callback_count; i++) {
        callbacks[i]();
    }
}

// Subject
SingletonInstance(Subject) {
    int state;
    void SetState(int s) {
        state = s;
        NotifyObservers();
    }
    int GetState() {
        return state;
    }
};

// ConcreteSubject
void ConcreteSubject_SetState(int s) {
    Subject_SetState(GetInstance(), s);
}

// Observer
typedef struct {
    int id;
    void (*Update)(int);
} Observer;

void Observer_Update(int state) {
    printf("Observer %d received state: %d\n", id, state);
}

Observer observers[10];

void AddObserver(int id) {
    observers[id].id = id;
    observers[id].Update = Observer_Update;
    RegisterCallback((Callback)observers[id].Update);
}

// Main
int main() {
    srand(time(NULL));
    CreateObject = (ObjectFactory)Subject_SetState;
    AddObserver(1);
    AddObserver(2);
    for (int i = 0; i < 10; i++) {
        int state = rand() % 100;
        CreateObject(state);
    }
    return 0;
}