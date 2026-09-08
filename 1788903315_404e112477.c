#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char name[50];
} Product;

typedef struct {
    Product **products;
    int count;
} Inventory;

void addProduct(Inventory *inv, Product *prod) {
    inv->products = realloc(inv->products, (inv->count + 1) * sizeof(Product *));
    inv->products[inv->count] = prod;
    inv->count++;
}

void printInventory(Inventory *inv) {
    for (int i = 0; i < inv->count; i++) {
        printf("ID: %d, Name: %s\n", inv->products[i]->id, inv->products[i]->name);
    }
}

void destroyInventory(Inventory *inv) {
    for (int i = 0; i < inv->count; i++) {
        free(inv->products[i]);
    }
    free(inv->products);
}

int main() {
    Inventory inv = {NULL, 0};
    Product prod1 = {1, "Apple"};
    Product prod2 = {2, "Banana"};
    addProduct(&inv, &prod1);
    addProduct(&inv, &prod2);
    printInventory(&inv);
    destroyInventory(&inv);
    return 0;
}