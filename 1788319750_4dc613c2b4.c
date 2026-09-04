#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* factory_method(const char* type) {
    if (strcmp(type, "circle") == 0) {
        return (void*)malloc(sizeof(int)); // Simplified circle creation
    } else if (strcmp(type, "square") == 0) {
        return (void*)malloc(sizeof(int)); // Simplified square creation
    } else {
        return NULL;
    }
}

void* product_method(void* product) {
    free(product);
    return NULL;
}

int main() {
    srand(time(0));
    const char* types[] = {"circle", "square"};
    int type_index = rand() % 2;
    void* product = factory_method(types[type_index]);
    if (product != NULL) {
        printf("Product created: %s\n", types[type_index]);
        product = product_method(product);
        printf("Product destroyed\n");
    } else {
        printf("Invalid product type\n");
    }
    return 0;
}