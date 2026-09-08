#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer Observer;
typedef struct Subject Subject;

struct Observer {
    void (*update)(Observer *, int);
    Subject *subject;
};

struct Subject {
    int state;
    Observer **observers;
    int num_observers;
    Subject() : state(0), observers(NULL), num_observers(0) {}
    void attach(Observer *observer) {
        observers = (Observer **)realloc(observers, (num_observers + 1) * sizeof(Observer *));
        observers[num_observers++] = observer;
        observer->subject = this;
    }
    void notify() {
        for (int i = 0; i < num_observers; i++) {
            observers[i]->update(observers[i], state);
        }
    }
    void set_state(int new_state) {
        state = new_state;
        notify();
    }
};

void update_observer(Observer *observer, int state) {
    printf("Observer updated with state: %d\n", state);
}

int main() {
    srand(time(NULL));

    Subject subject;
    Observer observer1, observer2;

    observer1.update = update_observer;
    observer2.update = update_observer;

    subject.attach(&observer1);
    subject.attach(&observer2);

    for (int i = 0; i < 5; i++) {
        int new_state = rand() % 100;
        subject.set_state(new_state);
        sleep(1);
    }

    return 0;
}