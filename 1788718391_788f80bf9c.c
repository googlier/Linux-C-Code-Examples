#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int choice = rand() % 3;

    switch (choice) {
        case 0:
            // Singleton Pattern
            printf("Implementing Singleton Pattern\n");
            int* instance = NULL;

            int* getInstance() {
                if (instance == NULL) {
                    instance = (int*)malloc(sizeof(int));
                    *instance = 0;
                }
                return instance;
            }

            *getInstance() = *getInstance() + 1;
            printf("Instance count: %d\n", *getInstance());
            break;
        case 1:
            // Observer Pattern
            printf("Implementing Observer Pattern\n");
            void (*callback)(int);

            void registerCallback(void (*cb)(int)) {
                callback = cb;
            }

            void notifyObservers(int value) {
                if (callback != NULL) {
                    callback(value);
                }
            }

            void printValue(int value) {
                printf("Observed value: %d\n", value);
            }

            registerCallback(printValue);
            notifyObservers(42);
            break;
        case 2:
            // Strategy Pattern
            printf("Implementing Strategy Pattern\n");
            int calculate(int a, int b, int (*operation)(int, int)) {
                return operation(a, b);
            }

            int add(int a, int b) {
                return a + b;
            }

            int subtract(int a, int b) {
                return a - b;
            }

            int result = calculate(10, 5, add);
            printf("Result of addition: %d\n", result);

            result = calculate(10, 5, subtract);
            printf("Result of subtraction: %d\n", result);
            break;
        default:
            printf("Unknown pattern\n");
            break;
    }

    return 0;
}