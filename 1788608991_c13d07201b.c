#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    int id;
    char name[20];
} Product;

typedef struct {
    Product* products;
    int count;
} Inventory;

Inventory* create_inventory(int size) {
    Inventory* inv = (Inventory*)malloc(sizeof(Inventory));
    inv->products = (Product*)malloc(size * sizeof(Product));
    inv->count = 0;
    return inv;
}

void add_product(Inventory* inv, int id, const char* name) {
    if (inv->count < 10) {
        inv->products[inv->count].id = id;
        strcpy(inv->products[inv->count].name, name);
        inv->count++;
    }
}

void display_inventory(Inventory* inv) {
    for (int i = 0; i < inv->count; i++) {
        printf("ID: %d, Name: %s\n", inv->products[i].id, inv->products[i].name);
    }
}

void destroy_inventory(Inventory* inv) {
    free(inv->products);
    free(inv);
}

int main() {
    srand(time(NULL));
    Inventory* inv = create_inventory(10);
    for (int i = 0; i < 10; i++) {
        add_product(inv, i, "Product");
    }
    display_inventory(inv);
    destroy_inventory(inv);
    return 0;
}