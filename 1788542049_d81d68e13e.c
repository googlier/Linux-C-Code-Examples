#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct {
    int id;
    char name[50];
    int quantity;
} InventoryItem;

typedef struct {
    InventoryItem *items;
    int count;
} Inventory;

Inventory* create_inventory() {
    Inventory *inv = (Inventory*)malloc(sizeof(Inventory));
    inv->items = (InventoryItem*)malloc(MAX_ITEMS * sizeof(InventoryItem));
    inv->count = 0;
    return inv;
}

void add_item(Inventory *inv, int id, char *name, int quantity) {
    if (inv->count < MAX_ITEMS) {
        inv->items[inv->count].id = id;
        strcpy(inv->items[inv->count].name, name);
        inv->items[inv->count].quantity = quantity;
        inv->count++;
    }
}

int find_item(Inventory *inv, int id) {
    for (int i = 0; i < inv->count; i++) {
        if (inv->items[i].id == id) {
            return i;
        }
    }
    return -1;
}

void update_item(Inventory *inv, int id, int quantity) {
    int index = find_item(inv, id);
    if (index != -1) {
        inv->items[index].quantity = quantity;
    }
}

void print_inventory(Inventory *inv) {
    printf("Inventory:\n");
    for (int i = 0; i < inv->count; i++) {
        printf("ID: %d, Name: %s, Quantity: %d\n", inv->items[i].id, inv->items[i].name, inv->items[i].quantity);
    }
}

int main() {
    Inventory *inv = create_inventory();
    add_item(inv, 1, "Apple", 50);
    add_item(inv, 2, "Banana", 30);
    update_item(inv, 1, 60);
    print_inventory(inv);
    free(inv->items);
    free(inv);
    return 0;
}