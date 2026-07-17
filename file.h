#ifndef FILE_H
#define FILE_H

#include "item.h"

void loadInventory(struct item inventory[], int *item_count);
void saveInventory(struct item inventory[], int item_count);

#endif