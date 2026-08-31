#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static int *instance = NULL;
int get_instance() {
    if (instance == NULL) {
        instance = (int *)malloc(sizeof(int));
        *instance = 0;
    }
    return *instance;
}

// Factory Method Pattern
typedef int (*ProductFactory)(void);
int create_productA() {
    return get_instance() * 2;
}
int create_productB() {
    return get_instance() * 3;
}
ProductFactory factory_methods[2] = {create_productA, create_productB};

int main() {
    srand(time(NULL));
    int choice = rand() % 2;
    int product = factory_methods[choice]();
    printf("Product: %d\n", product);
    return 0;
}