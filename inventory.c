#include <stdio.h>
#include "item.h"
#include "file.h"

#define MAX_ITEMS 100

/* Inventory Storage */
static struct item inventory[MAX_ITEMS];
static int item_count = 0;

/* Function Prototypes */
void additem(struct item *item);
void removeitem(void);
void edititem(void);
void displayitem(void);
void searchitem(void);
int findItemByID(int id);

int findItemByID(int id)
{
    for (int i = 0; i < item_count; i++)
    {
        if (inventory[i].id == id)
        {
            return i;
        }
    }

    return -1;
}

void additem(struct item *item)
{
    if (item_count >= MAX_ITEMS)
    {
        printf("Inventory Full!\n");
        return;
    }
    printf("Enter item id: ");
    scanf("%d", &item->id);

    printf("Enter item name: ");
    scanf("%19s", item->name);

    printf("Enter item category: ");
    scanf("%19s", item->category);

    printf("Enter item price: ");
    scanf("%d", &item->price);

    printf("Enter item stock: ");
    scanf("%d", &item->stock);

    printf("Enter item low stock limit: ");
    scanf("%d", &item->low_stock_limit);

    item_count++;

    saveInventory(inventory, item_count);

    printf("\nItem added successfully!\n");
}

void removeitem(void)
{
    if (item_count == 0)
    {
        printf("\nInventory is empty!\n");
        return;
    }

    int id;

    printf("Enter Item ID to delete: ");
    scanf("%d", &id);

    /* Find the item */
    int index = findItemByID(id);

    if (index == -1)
    {
        printf("Item not found!\n");
        return;
    }

    int choice;

    printf("\nItem Found:\n");
    printf("ID : %d\n", inventory[index].id);
    printf("Name : %s\n", inventory[index].name);
    printf("Category : %s\n", inventory[index].category);
    printf("\nAre you sure?\n");
    printf("1. Yes\n");
    printf("2. No\n");
    printf("Choice: ");
    scanf("%d", &choice);

    if (choice != 1)
    {
        printf("Delete cancelled.\n");
        return;
    }

    /* Shift all items left */
    for (int i = index; i < item_count - 1; i++)
    {
        inventory[i] = inventory[i + 1];
    }

    item_count--;
    saveInventory(inventory, item_count);

    printf("Item deleted successfully!\n");
}

void edititem(void)
{
    if (item_count == 0)
    {
        printf("\nInventory is empty!\n");
        return;
    }

    int id;

    printf("Enter Item ID to edit: ");
    scanf("%d", &id);

    /* Find the item */
    int index = findItemByID(id);

    if (index == -1)
    {
        printf("Item not found!\n");
        return;
    }

    int choice;

    printf("\nItem Found:\n");
    printf("ID : %d\n", inventory[index].id);
    printf("Name : %s\n", inventory[index].name);
    printf("Category : %s\n", inventory[index].category);
    printf("\nAre you sure?\n");
    printf("1. Yes\n");
    printf("2. No\n");
    printf("Choice: ");
    scanf("%d", &choice);

    if (choice != 1)
    {
        printf("Edit cancelled.\n");
        return;
    }

    /* Shift all items left */
    printf("Enter new item id: ");
    scanf("%d", &inventory[index].id);
    printf("Enter new item name: ");
    scanf("%19s", inventory[index].name);
    printf("Enter new item category: ");
    scanf("%19s", inventory[index].category);
    printf("Enter new item price: ");
    scanf("%d", &inventory[index].price);
    printf("Enter new item stock: ");
    scanf("%d", &inventory[index].stock);
    printf("Enter new item low stock limit: ");
    scanf("%d", &inventory[index].low_stock_limit);

    saveInventory(inventory, item_count);

    printf("Item edited successfully!\n");
}

void searchitem(void)
{
    int id;
    printf("Enter Item ID to search: ");
    scanf("%d", &id);

    int index = findItemByID(id);

    /* Find the item */
    if (index == -1)
    {
        printf("Item not found!\n");
        return;
    }
    printf("\nItem Found:\n");
    printf("ID : %d\n", inventory[index].id);
    printf("Name : %s\n", inventory[index].name);
    printf("Category : %s\n", inventory[index].category);
    printf("Price : %d\n", inventory[index].price);
    printf("Stock : %d\n", inventory[index].stock);
    printf("Low Stock Limit : %d\n", inventory[index].low_stock_limit);
    return;
}

void displayitem(void)
{
    if (item_count == 0)
    {
        printf("\nInventory is empty!\n");
        return;
    }

    printf("\n-----------------------------------------------------------------------------\n");
    printf("%-5s %-15s %-15s %-8s %-8s %-8s\n",
           "ID", "Name", "Category", "Price", "Stock", "Low");

    for (int i = 0; i < item_count; i++)
    {
        printf("%-5d %-15s %-15s %-8d %-8d %-8d\n",
               inventory[i].id,
               inventory[i].name,
               inventory[i].category,
               inventory[i].price,
               inventory[i].stock,
               inventory[i].low_stock_limit);
    }

    printf("-----------------------------------------------------------------------------\n");
}

void inventory_menu(void)
{
    while (1)
    {
        int inv_choice;

        printf("\n-------- INVENTORY --------\n");
        printf("1. Add item\n");
        printf("2. Remove item\n");
        printf("3. Edit item\n");
        printf("4. Display\n");
        printf("5. Search\n");
        printf("6. Back\n");

        printf("Enter your choice: ");
        scanf("%d", &inv_choice);

        if (inv_choice < 1 || inv_choice > 6)
        {
            printf("Invalid choice!\n");
            continue;
        }

        switch (inv_choice)
        {
        case 1:
            additem(&inventory[item_count]);
            break;

        case 2:
            removeitem();
            break;

        case 3:
            edititem();
            break;

        case 4:
            displayitem();
            break;

        case 5:
            searchitem();
            break;

        case 6:
            return;
        }
    }
}

int main(void)
{
    loadInventory(inventory, &item_count);
    printf("Loaded items = %d\n", item_count);
    inventory_menu();
    return 0;
}