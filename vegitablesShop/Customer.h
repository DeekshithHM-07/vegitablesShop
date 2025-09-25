#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <vector>
#include "Vegetable.h"

#define InfinetLoop 1

class Customer
{
public:
    Customer();
    ~Customer();

    void display(vector<Vegetable>  selectedVegetables);
    int customerMenu(vector<Vegetable> & shopVegetables,vector<Vegetable> & selectedVegetables);
    void addVegetabele(vector<Vegetable> & shopVegetables,vector<Vegetable> & selectedVegetables);
    void removeVegetable(vector<Vegetable> & selectedVegetables);
    void pay(vector<Vegetable> &selectedVegetables,vector<Vegetable> &shopVegetables);

private:
    enum CustomerMenu
    {
        Add=1,
        Remove,
        Pay,
        DisplayList,
        Exit
    };
    string m_name;
    string m_pdhoneNumber;
};

#endif // CUSTOMER_H
