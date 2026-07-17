#ifndef ITEM_H
#define ITEM_H

struct item
{
    int id;
    char name[20];
    char category[20];
    int price;
    int stock;
    int low_stock_limit;
};

#endif