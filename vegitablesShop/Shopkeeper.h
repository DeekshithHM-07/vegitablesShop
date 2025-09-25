#ifndef SHOPKEEPER_H
#define SHOPKEEPER_H

#include "Vegetable.h"

#include <vector>

#define InfinetLoop 1

class ShopKeeper
{
public:
    ShopKeeper();
    ~ShopKeeper();

    int insertVegetableToDb(Vegetable vegetables);
    void updateVegetableInDb(vector<Vegetable> &vegetable,string id);
    void deleteVegetableInDb(vector<Vegetable> &vegetable,string id);

    int ShopKeeperMenu(vector<Vegetable> &ShopVegetables,int & numberOfVegetables);

    void addVegetabele(vector<Vegetable> &ShopVegetables,int & numberOfVegetables);

    int updateVegetabele(vector<Vegetable> &ShopVegetables);
    void updateStock(vector<Vegetable> & shopVegetables,string id);
    void updatePrice(vector<Vegetable> & shopVegetables,string id);

    void deleteVegetable(vector<Vegetable> &ShopVegetables,int & numberOfVegetables);

    void finalBill(vector<Vegetable> & selectedVegetables);

    void display(vector<Vegetable> shopVegetables);

private:
    enum ShopKeeperMenu
    {
        DispalyList=1,
        Add,
        update,
        delet,
        ExitShopKeeperMenu
    };
    enum UpdateMenu
    {
        Price=1,
        Stock,
        ExitUpdateMenu
    };
    string m_name;
    string m_number;
    string m_address;
};

#endif // SHOPKEEPER_H
