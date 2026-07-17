#include <stdio.h>
#include "file.h"

// function prototype
// void loadInventory(void);
// void saveInventory(void);

// function code -
void loadInventory(struct item inventory[], int *item_count)
{
    FILE *fp;

    fp = fopen("inventory.dat", "rb");

    if (fp == NULL)
    {
        return;
    }

    *item_count = 0;

    while (fread(&inventory[*item_count],
                 sizeof(struct item),
                 1,
                 fp) == 1)
    {
        (*item_count)++;
    }

    fclose(fp);
}

void saveInventory(struct item inventory[], int item_count)
{
    FILE *fp;

    fp = fopen("inventory.dat", "wb");

    if (fp == NULL)
    {
        printf("Error opening file.\n");
        return;
    }

    for (int i = 0; i < item_count; i++)
    {
        fwrite(&inventory[i],
               sizeof(struct item),
               1,
               fp);
    }

    fclose(fp);
}