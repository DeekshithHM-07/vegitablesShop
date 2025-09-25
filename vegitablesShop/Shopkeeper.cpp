#include "Shopkeeper.h"
#include "sqlite3.h"

ShopKeeper::ShopKeeper()
{
    cout<<"ShopKeeper Cunstructor "<<endl;
}

ShopKeeper::~ShopKeeper()
{
    cout<<"ShopKeeper Destructor"<<endl;
}

int ShopKeeper::insertVegetableToDb(Vegetable vegetable)
{
    sqlite3 *shopDb;
    sqlite3_stmt *stmt;

    int checkSqlStatment;
    sqlite3_open("shop.db",&shopDb);


    const char *insertSqlStatment=
        "INSERT INTO vegetables (Name,Id,Price,Stock) VALUES(?, ?, ?, ?) ;";


    checkSqlStatment=sqlite3_prepare_v2(shopDb,insertSqlStatment,-1,&stmt,NULL);

    if(checkSqlStatment != SQLITE_OK)
    {
        cout<<"Failed to prepare statement "<<sqlite3_errmsg(shopDb)<<endl;
    }
    else
    {
        string name=vegetable.getVegetabelName();
        string id=vegetable.getVegetabelId();

        sqlite3_bind_text(stmt,1,name.c_str(),-1,SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt,2,id.c_str(),-1,SQLITE_TRANSIENT);
        sqlite3_bind_double(stmt,3,vegetable.getPrice());
        sqlite3_bind_double(stmt,4,vegetable.getStock());

        checkSqlStatment=sqlite3_step(stmt);

        if(checkSqlStatment != SQLITE_DONE)
        {
            return 1;
            cout<<"Felid to Add"<<sqlite3_errmsg(shopDb);
        }

    }
    sqlite3_finalize(stmt);
    sqlite3_close(shopDb);
    return 0;
}
int ShopKeeper::ShopKeeperMenu(vector<Vegetable> &ShopVegetables,int & numberOfVegetables)
{

    int choice;

    while(InfinetLoop)
    {
        cout<<"Enter"<<endl;
        cout<<"1.Display List"<<endl;
        cout<<"2.Add Vegetable"<<endl;
        cout<<"3.Update Vegetable"<<endl;
        cout<<"4.Delete Vegetable"<<endl;
        cout<<"5.Exit"<<endl;
        cin>>choice;

        switch (choice)
        {
        case DispalyList:
            display(ShopVegetables);
            break;
        case Add:
            addVegetabele(ShopVegetables,numberOfVegetables);
            break;
        case update:
            updateVegetabele(ShopVegetables);
            break;
        case delet:
            deleteVegetable(ShopVegetables,numberOfVegetables);
            break;
        case ExitShopKeeperMenu:
            return 0;
            break;
        default:
            cout<<"Enter Valid Choice"<<endl;
        }
    }
}

void ShopKeeper::addVegetabele(vector<Vegetable> & ShopVegetables,int & numberOfVegetables)
{
    string name,id;
    double price ,stock;

    Vegetable vegetable;

    cout<<"Enter Vegetable Name To Add"<<endl;
    cin>>name;

    cout<<"Enter Vegetable Id "<<endl;
    cin>>id;

    cout<<"Enter Price of Vegetable "<<name<<endl;
    cin>>price;

    cout<<"Enter Stock of Vegetable "<<name<<endl;
    cin>>stock;

    vegetable=Vegetable(name,id,stock,price);

    if(insertVegetableToDb(vegetable) != 1)
    {
        ShopVegetables.push_back(vegetable);
        numberOfVegetables++;
    }
}

void ShopKeeper::updateVegetableInDb(vector<Vegetable> &vegetables,string id)
{
    sqlite3 *shopDb;
    sqlite3_stmt *stmt;

    int checkSqlStatment;
    sqlite3_open("shop.db",&shopDb);

    const char *updateSqlStatment="UPDATE vegetables SET Price=?,Stock=? WHERE Id = ?;";

    checkSqlStatment = sqlite3_prepare_v2(shopDb, updateSqlStatment, -1, &stmt, NULL);

    if (checkSqlStatment != SQLITE_OK)
    {
        cout<<"Failed to prepare statement:"<< sqlite3_errmsg(shopDb)<<endl;
    }
    else
    {
        for(auto i=vegetables.begin();i!=vegetables.end();i++)
        {
            if(i->getVegetabelName() == id)
            {
                sqlite3_bind_double(stmt,1,i->getPrice());
                sqlite3_bind_double(stmt,2,i->getStock());
                sqlite3_bind_text(stmt,3,i->getVegetabelId().c_str(),-1,SQLITE_TRANSIENT);
            }
        }
        checkSqlStatment=sqlite3_step(stmt);

        if(checkSqlStatment !=  SQLITE_DONE)
            cout<<"Felid to Add"<<sqlite3_errmsg(shopDb);
    }
    sqlite3_finalize(stmt);
    sqlite3_close(shopDb);
}
int ShopKeeper::updateVegetabele(vector<Vegetable> &ShopVegetables)
{
    int choice=0,checkVege=0;
    string id;

    cout<<"Enter Id of Vegetable to Update"<<endl;
    cin>>id;

    for(auto i=ShopVegetables.begin();i!=ShopVegetables.end();i++)
    {
        if(i->getVegetabelName()== id)
            checkVege=1;
    }

    if(checkVege != 1)
    {
        cout<<"Enterd Vegetable is not the in Shop "<<endl;
        return 0;
    }

    while(InfinetLoop)
    {

        cout<<"Enter "<<endl;
        cout<<"1.Price"<<endl;
        cout<<"2.Stock"<<endl;
        cout<<"3.Exit"<<endl;
        cout<<"Enter choice"<<endl;
        cin>>choice;
        switch(choice)
        {
        case Price:
            updatePrice(ShopVegetables,id);
            break;
        case Stock:
            updateStock(ShopVegetables,id);
            break;
        case ExitUpdateMenu:
            return 0;
        default:
            cout<<"Enter Valid Choice"<<endl;
        }
    }
}

void ShopKeeper::updatePrice(vector<Vegetable> &shopVegetables,string id)
{
    double price;

    cout<<"Enter new Price value for Vegetable"<<endl;
    cin>>price;

    for(auto i=shopVegetables.begin();i!=shopVegetables.end();i++)
    {
        if(i->getVegetabelName() == id)
        {
            i->setPrice(price);
            updateVegetableInDb(shopVegetables,id);
            break;
        }
    }
}

void ShopKeeper::updateStock(vector<Vegetable> &shopVegetables, string id)
{
    double stock;

    cout<<"Enter new Stock of vegetable "<<endl;
    cin>>stock;

    for(auto i=shopVegetables.begin();i!=shopVegetables.end();i++)
    {
        if(i->getVegetabelName() == id)
        {
            i->setStock(i->getStock() + stock);
            updateVegetableInDb(shopVegetables,id);
            break;
        }
    }
}

void ShopKeeper::deleteVegetableInDb(vector<Vegetable> &vegetables,string id)
{
    sqlite3 *shopDb;
    sqlite3_stmt *stmt;

    int checkSqlStatment;
    sqlite3_open("shop.db",&shopDb);

    const char *deleteSqlStatment="DELETE FROM vegetables WHERE Id = ?;";

    checkSqlStatment = sqlite3_prepare_v2(shopDb, deleteSqlStatment, -1, &stmt, NULL);

    if (checkSqlStatment != SQLITE_OK)
    {
        cout<<"Failed to prepare statement:"<< sqlite3_errmsg(shopDb)<<endl;
    }
    else
    {
        for(auto i=vegetables.begin();i!=vegetables.end();i++)
        {
            if(i->getVegetabelName() == id)
                sqlite3_bind_text(stmt,1,i->getVegetabelId().c_str(),-1,SQLITE_TRANSIENT);
        }
        checkSqlStatment=sqlite3_step(stmt);

        if(checkSqlStatment != SQLITE_DONE)
            cout<<"Felid to Add"<<sqlite3_errmsg(shopDb);
    }
    sqlite3_finalize(stmt);
    sqlite3_close(shopDb);

}

void ShopKeeper::deleteVegetable(vector<Vegetable> &shopVegetables,int & numberOfVegetables)
{
    string id;

    int checkVege=0;

    cout<<"Enter Id of Vegetable to remove"<<endl;
    cin>>id;

    for(auto i=shopVegetables.begin();i!=shopVegetables.end();i++)
    {
        if(i->getVegetabelName() == id)
        {
            deleteVegetableInDb(shopVegetables,id);
            shopVegetables.erase(i);
            checkVege=1;
            cout<<"Vegetable is Removed"<<endl;
            numberOfVegetables--;
        }
    }
    if(checkVege != 1)
        cout<<"Entered Vegetable is not there in shop"<<endl;
}

void ShopKeeper::finalBill(vector<Vegetable>& selectedVegetables)
{
    double totalPrice=0;

    for(auto i =selectedVegetables.begin(); i != selectedVegetables.end();i++ )
    {
        cout<<i->getVegetabelName()<<" : "<<i->getStock()<<" kg X"<<i->getPrice()<<" rs = "<<i->getStock()*i->getPrice()<<endl;
        totalPrice+=i->getStock()*i->getPrice();
    }

    cout<<"Total Amount : "<<totalPrice<<endl;
    cout<<"Thank You Vist Again "<<endl;
}

void ShopKeeper::display(vector<Vegetable> shopVegetables)
{
    cout<<"      Name       "<<"  ID    "<<"Quantity in kg        "<<"Price per kg"<<endl;
    cout<<"-------------------------------------------------------------"<<endl;
    for(auto i =shopVegetables.begin(); i != shopVegetables.end();i++ )
    {
        cout.width(10);
        cout<<i->getVegetabelName();
        cout.width(10);
        cout<<i->getVegetabelId();
        cout.width(15);
        cout<<i->getStock();
        cout.width(20);
        cout<<i->getPrice()<<endl;
    }
    cout<<endl;
}
