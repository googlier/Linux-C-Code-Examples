#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VALUE 100

int main() {
    srand(time(NULL));
    int value = rand() % MAX_VALUE;

    if (value < 33) {
        // Singleton Pattern
        static int instance = 0;
        printf("Singleton instance: %d\n", instance++);
    } else if (value < 66) {
        // Factory Method Pattern
        void* create_product() {
            return malloc(sizeof(int));
        }
        void destroy_product(void* product) {
            free(product);
        }
        int* product = (int*)create_product();
        *product = 42;
        printf("Factory Method product: %d\n", *product);
        destroy_product(product);
    } else {
        // Strategy Pattern
        void strategy_one(int* data) {
            *data = *data * 2;
        }
        void strategy_two(int* data) {
            *data = *data + 5;
        }
        void execute_strategy(void (*strategy)(int*), int* data) {
            strategy(data);
        }
        int data = 10;
        execute_strategy(strategy_one, &data);
        printf("Strategy result: %d\n", data);
    }

    return 0;
}