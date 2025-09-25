#ifndef SHOP_H
#define SHOP_H

#include <vector>
#include <string>

using namespace std;

class Vegetable;

class Shop
{
public:
    int   virtual shopMenu()=0;
    void  virtual displayShopDetails(vector<Vegetable> & shopVegetables)=0;
protected:
    string m_name;
    string m_address;
    string m_gstNumber;
};

#endif // SHOP_H
