#ifndef VEGETABLE_H
#define VEGETABLE_H

#include <iostream>
#include <string>

using namespace std;

class Vegetable
{
public:
    Vegetable();
    Vegetable(string vegetableName,string vegetableId,double Stock,double price);

    ~Vegetable();

    void display();

    void setVegetableName(string vegetableName);
    string getVegetabelName();

    void setVegetableId(string vegetableId);
    string getVegetabelId();

    void setStock(double Stock);
    double getStock();

    void setPrice(double price);
    double getPrice();

private:

    string m_vegetableName;
    string m_vegetableId;
    double m_Stock;
    double m_price;
};

#endif // VEGETABLE_H
