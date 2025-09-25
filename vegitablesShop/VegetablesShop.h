#ifndef VEGETABLESSHOP_H
#define VEGETABLESSHOP_H

#include "Shop.h"

#include <iostream>
#include <string>

#define InfinetLoop 1

class VegetablesShop:public Shop
{
public:
    VegetablesShop();
    VegetablesShop(string shopName);
    ~VegetablesShop();

    void readVegetablesDB(vector<Vegetable> & shopVegetables);
    int shopMenu();
    void displayShopDetails(vector<Vegetable> & vegetables);
    void display(vector<Vegetable> & vegetables);

private:
    enum ShopMenu
    {
        Display=1,
        Shopkeeper,
        customer,
        Exit
    };
    int m_numberOfVegetables;
    int m_numberOfCostumers;
    double m_totalIncome;
};

#endif // VEGETABLESSHOP_H
