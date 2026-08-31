```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int id;
    char name[50];
} Product;

typedef struct {
    Product products[100];
    int count;
} ProductList;

void addProduct(ProductList *list, int id, const char *name) {
    if (list->count < 100) {
        list->products[list->count].id = id;
        snprintf(list->products[list->count].name, 50, "%s", name);
        list->count++;
    }
}

void displayProducts(ProductList *list) {
    for (int i = 0; i < list->count; i++) {
        printf("ID: %d, Name: %s\n", list->products[i].id, list->products[i].name);
    }
}

int main() {
    srand(time(NULL));
    ProductList productList;
    productList.count = 0;

    addProduct(&productList, 1, "Laptop");
    addProduct(&productList, 2, "Smartphone");
    addProduct(&productList, 3, "Tablet");

    displayProducts(&productList);

    return 0;
}
```