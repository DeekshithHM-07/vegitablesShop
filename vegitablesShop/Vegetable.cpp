#include "Vegetable.h"

Vegetable::Vegetable()
{
    cout<<"Defult Vegetable Canstructor"<<endl;
}

Vegetable::Vegetable(string vegetableName,string vegetableId, double Stock, double price)
{
    m_vegetableName=vegetableName;
    m_Stock=Stock;
    m_price=price;
    m_vegetableId=vegetableId;
}

Vegetable::~Vegetable()
{
    cout<<"vegetable destructor"<<endl;
}

void Vegetable::setVegetableId(string vegetableId)
{
    m_vegetableId=vegetableId;
}
string Vegetable::getVegetabelId()
{
    return m_vegetableId;
}

void Vegetable::setPrice(double price)
{
    m_price=price;
}
double Vegetable::getPrice()
{
    return m_price;
}

void Vegetable::setStock(double Stock)
{
    m_Stock=Stock;
}
double Vegetable::getStock()
{
    return m_Stock;
}

void Vegetable::setVegetableName(string vegetableName)
{
    m_vegetableName=vegetableName;
}
string Vegetable::getVegetabelName()
{
    return m_vegetableName;
}


void Vegetable::display()
{
    cout.width(15);
    cout<<getVegetabelName();
    cout.width(15);
    cout<<getPrice()<<endl;
}
