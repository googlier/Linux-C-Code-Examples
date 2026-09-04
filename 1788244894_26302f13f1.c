#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int choice = rand() % 3 + 1;

    if (choice == 1) {
        // Strategy Pattern
        typedef struct {
            void (*execute)(void);
        } Strategy;

        void strategyA(void) {
            printf("Executing Strategy A\n");
        }

        void strategyB(void) {
            printf("Executing Strategy B\n");
        }

        Strategy strategies[] = {strategyA, strategyB};
        int randomStrategy = rand() % 2;
        strategies[randomStrategy]();
    } else if (choice == 2) {
        // Singleton Pattern
        typedef struct {
            int value;
            int (*getValue)(void);
        } Singleton;

        Singleton* getInstance(void) {
            static Singleton instance = {42, NULL};
            if (instance.getValue == NULL) {
                instance.getValue = &instance.value;
            }
            return &instance;
        }

        Singleton* singleton = getInstance();
        printf("Singleton Value: %d\n", *singleton->getValue);
    } else {
        // Factory Pattern
        typedef struct {
            void (*create)(void);
        } Product;

        void productA(void) {
            printf("Creating Product A\n");
        }

        void productB(void) {
            printf("Creating Product B\n");
        }

        Product products[] = {productA, productB};
        int randomProduct = rand() % 2;
        products[randomProduct]();
    }

    return 0;
}