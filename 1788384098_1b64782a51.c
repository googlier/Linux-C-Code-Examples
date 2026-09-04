#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char name[20];
} Product;

typedef struct {
    Product products[100];
    int count;
} Inventory;

void addProduct(Inventory *inventory, int id, const char *name) {
    if (inventory->count < 100) {
        inventory->products[inventory->count].id = id;
        strcpy(inventory->products[inventory->count].name, name);
        inventory->count++;
    }
}

Product* searchProduct(Inventory *inventory, int id) {
    for (int i = 0; i < inventory->count; i++) {
        if (inventory->products[i].id == id) {
            return &inventory->products[i];
        }
    }
    return NULL;
}

void removeProduct(Inventory *inventory, int id) {
    for (int i = 0; i < inventory->count; i++) {
        if (inventory->products[i].id == id) {
            for (int j = i; j < inventory->count - 1; j++) {
                inventory->products[j] = inventory->products[j + 1];
            }
            inventory->count--;
            break;
        }
    }
}

int main() {
    Inventory inventory;
    inventory.count = 0;

    addProduct(&inventory, 1, "Laptop");
    addProduct(&inventory, 2, "Mouse");
    addProduct(&inventory, 3, "Keyboard");

    Product *product = searchProduct(&inventory, 2);
    if (product) {
        printf("Found product: %d, %s\n", product->id, product->name);
    } else {
        printf("Product not found\n");
    }

    removeProduct(&inventory, 2);

    product = searchProduct(&inventory, 2);
    if (product) {
        printf("Found product: %d, %s\n", product->id, product->name);
    } else {
        printf("Product not found\n");
    }

    return 0;
}