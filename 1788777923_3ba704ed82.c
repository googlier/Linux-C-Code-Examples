#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Design Pattern

typedef struct Product {
    void (*use)(struct Product*);
} Product;

void useBook(Product* p) {
    printf("Reading a book\n");
}

void usePen(Product* p) {
    printf("Writing with a pen\n");
}

Product* createProduct(char* type) {
    if (strcmp(type, "Book") == 0) {
        Product* product = malloc(sizeof(Product));
        product->use = useBook;
        return product;
    } else if (strcmp(type, "Pen") == 0) {
        Product* product = malloc(sizeof(Product));
        product->use = usePen;
        return product;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    char* types[] = {"Book", "Pen"};
    Product* product = createProduct(types[rand() % 2]);
    product->use(product);
    free(product);
    return 0;
}