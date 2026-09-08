#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int choice = rand() % 3;

    if (choice == 0) {
        // Strategy Pattern
        typedef void (*Strategy)();

        void strategyA() {
            printf("Executing Strategy A\n");
        }

        void strategyB() {
            printf("Executing Strategy B\n");
        }

        Strategy currentStrategy;
        if (rand() % 2 == 0) {
            currentStrategy = strategyA;
        } else {
            currentStrategy = strategyB;
        }

        currentStrategy();
    } else if (choice == 1) {
        // Singleton Pattern
        static int instance = 0;
        if (instance == 0) {
            printf("Singleton instance created\n");
            instance = 1;
        } else {
            printf("Singleton instance already exists\n");
        }
    } else {
        // Observer Pattern
        typedef void (*Callback)();

        void notifyObservers(Callback callback) {
            callback();
        }

        void observer1() {
            printf("Observer 1 notified\n");
        }

        void observer2() {
            printf("Observer 2 notified\n");
        }

        Callback observers[] = {observer1, observer2};
        for (int i = 0; i < 2; i++) {
            notifyObservers(observers[i]);
        }
    }

    return 0;
}