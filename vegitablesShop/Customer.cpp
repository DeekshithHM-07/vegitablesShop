#include "Customer.h"
#include "Shopkeeper.h"

Customer::Customer()
{
    cout<<"Customer Canstructor"<<endl;
}
Customer::~Customer()
{
    cout<<"Customer Destructor"<<endl;
}

int Customer::customerMenu(vector<Vegetable> & shopVegetables, vector<Vegetable> & selectedVegetables)
{
    int choice;

    while(InfinetLoop)
    {
        cout<<"Enter"<<endl;
        cout<<"1.Add Vegetable"<<endl;
        cout<<"2.Remove Vegetable"<<endl;
        cout<<"3.Pay"<<endl;
        cout<<"4.Display"<<endl;
        cout<<"5.Exit"<<endl;
        cin>>choice;

        switch (choice)
        {
        case Add:
            addVegetabele(shopVegetables,selectedVegetables);
            break;
        case Remove:
            removeVegetable(selectedVegetables);
            break;
        case Pay:
            pay(selectedVegetables,shopVegetables);
            return 0;
        case DisplayList:
            display(selectedVegetables);
            break;
        case Exit:
            return 1;
        default:
            cout<<"Enter Valid Choice"<<endl;
        }
    }
}

void Customer::addVegetabele(vector<Vegetable> & shopVegetables,vector<Vegetable> & selectedVegetables)
{
    int addVegCheck=0;

    string vegetableId;
    double requireMent=0;

    display(shopVegetables);

    cout<<"Enter vegetable Id"<<endl;
    cin>>vegetableId;
    cout<<"Qvantity in kilogram"<<endl;
    cin>>requireMent;

    for(auto i =shopVegetables.begin(); i != shopVegetables.end();i++ )
    {
        if(i->getVegetabelId() == vegetableId)
        {
            if(i->getStock() >= requireMent)
            {
                cout<<"Added To List"<<endl;
                selectedVegetables.push_back(Vegetable(i->getVegetabelName(),i->getVegetabelId(), requireMent,i->getPrice()));
                addVegCheck=1;
            }
            else
                cout<<"Not In Stock"<<"Stock :"<<i->getStock()<<endl;
        }
    }
    if(addVegCheck!=1)
        cout<<"Vegetable is Not There"<<endl;
}

void Customer::removeVegetable(vector<Vegetable> & selectedVegetables)
{
    string vegetableId;
    int addVegCheck=0;

    display(selectedVegetables);

    cout<<"Enter Vegetable Id to Remove"<<endl;
    cin>>vegetableId;

    for(auto i = selectedVegetables.begin(); i != selectedVegetables.end();i++ )
    {
        if(i->getVegetabelId() == vegetableId)
        {
            cout<<"Vegetable "<<i->getVegetabelName()<<" is Removed"<<endl;
            selectedVegetables.erase(i);
            addVegCheck=1;
            break;
        }
    }
    if(addVegCheck!=1)
        cout<<"Vegetable is not there in Selected List"<<endl;
}

void Customer::pay(vector<Vegetable> &selectedVegetables,vector<Vegetable> &shopVegetables)
{
    ShopKeeper naveen;
    naveen.finalBill(selectedVegetables);
    for(auto i = selectedVegetables.begin(); i != selectedVegetables.end();i++ )
    {
        for(auto j=shopVegetables.begin();j!=shopVegetables.end();j++)
        {
            if(i->getVegetabelName() == j->getVegetabelName())
                j->setStock(j->getStock() - i->getStock());
        }
    }
}

void Customer::display(vector<Vegetable> selectedVegetables)
{
    cout<<"       Name       "<<"      Id      "<<"Quantity in kg        "<<"Price per kg"<<endl;
    cout<<"-------------------------------------------------------------------------------"<<endl;
    for(auto i =selectedVegetables.begin(); i != selectedVegetables.end();i++ )
    {
        cout.width(10);
        cout<<i->getVegetabelName();
        cout.width(15);
        cout<<i->getVegetabelId();
        cout.width(15);
        cout<<i->getStock();
        cout.width(20);
        cout<<i->getPrice()<<endl;
    }
}

