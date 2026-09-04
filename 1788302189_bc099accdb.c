#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int choice = rand() % 2;
    if (choice == 0) {
        // Strategy Pattern
        typedef struct {
            void (*execute)();
        } Strategy;

        Strategy* strategy;
        if (rand() % 2 == 0) {
            // Concrete Strategy A
            strategy = (Strategy*)malloc(sizeof(Strategy));
            strategy->execute = ^{
                printf("Executing Strategy A\n");
            };
        } else {
            // Concrete Strategy B
            strategy = (Strategy*)malloc(sizeof(Strategy));
            strategy->execute = ^{
                printf("Executing Strategy B\n");
            };
        }

        strategy->execute();
        free(strategy);
    } else {
        // Factory Pattern
        typedef struct {
            int data;
            void (*display)();
        } Product;

        Product* createProduct(int data) {
            Product* product = (Product*)malloc(sizeof(Product));
            product->data = data;
            product->display = ^{
                printf("Product Data: %d\n", product->data);
            };
            return product;
        }

        Product* product = createProduct(rand() % 100);
        product->display();
        free(product);
    }

    return 0;
}