#include <sqlite3.h>
#include "VegetablesShop.h"
#include "Shopkeeper.h"

#include "Customer.h"

VegetablesShop::VegetablesShop()
{
    cout<<"New Shop Constructor is Created"<<endl;
}
VegetablesShop::VegetablesShop(string shopName)
{
    cout<<"Shop "<<shopName<<"is Opened"<<endl;
    m_name=shopName;
}
VegetablesShop::~VegetablesShop()
{
    cout<<"shop is closed"<<endl;
}

void VegetablesShop::readVegetablesDB(vector<Vegetable> & shopVegetables)
{
    sqlite3 *shopDb;
    sqlite3_stmt *stmt;

    int checkSqlFunction=1;

    char *errMsg;

    sqlite3_open("shop.db", &shopDb);

    const char *sqlCreatStatments = "CREATE TABLE IF NOT EXISTS vegetables("
                                    "Name TEXT , "
                                    "Id TEXT PRIMARY KEY NOT NULL, "
                                    "Price DOUBLE NOT NULL,"
                                    "Stock DOUBLE NOT NULL);";


    checkSqlFunction = sqlite3_exec(shopDb, sqlCreatStatments,0,0,&errMsg );

    if(checkSqlFunction != SQLITE_OK)
        cout<<"SQL error:"<<errMsg<<endl;
    else
        cout<<"db is Creacted"<<endl;

    const char *sqlSelectStatment="SELECT * FROM vegetables;";

    checkSqlFunction=sqlite3_prepare_v2(shopDb,sqlSelectStatment,-1,&stmt,NULL);

    if ( checkSqlFunction!= SQLITE_OK)
        cout<<"Failed to prepare statement "<<sqlite3_errmsg(shopDb)<<endl;
    else
    {
        Vegetable vegetable;
        while (sqlite3_step(stmt) == SQLITE_ROW)
        {
            vegetable.setVegetableName(reinterpret_cast<const char *>(sqlite3_column_text(stmt,0)));
            vegetable.setVegetableId(reinterpret_cast<const char *>(sqlite3_column_text(stmt,1)));
            vegetable.setPrice(sqlite3_column_double(stmt,2));
            vegetable.setStock(sqlite3_column_double(stmt,3));
            shopVegetables.push_back(vegetable);
            m_numberOfVegetables++;
        }
    }
}

void VegetablesShop::displayShopDetails(vector<Vegetable> & vegetables)
{
    cout<<"   Shop Name : "<<m_name<<endl;
    cout<<"     ---------------"<<endl;
    cout<<"Number of Vegetables:"<<m_numberOfVegetables<<endl<<endl;
    display(vegetables);
}

void VegetablesShop::display(vector<Vegetable> &vegetables)
{
    cout.width(20);
    cout<<"Vegetables List"<<endl;
    cout.width(15);
    cout<<"-------"<<endl;
    cout.width(15);
    cout<<"Name";
    cout.width(15);
    cout<<"Price"<<endl;
    cout<<"     ----------------------------------"<<endl;
    for(auto i =vegetables.begin(); i != vegetables.end();i++ )
    {
        i->display();
    }
    cout<<endl;
}

int VegetablesShop::shopMenu()
{
    int choice;

    vector<Vegetable> shopVegetables;

    readVegetablesDB(shopVegetables);


    while(InfinetLoop)
    {
        cout<<"Enter"<<endl;
        cout<<"1.Display"<<endl;
        cout<<"2.ShopKeeper"<<endl;
        cout<<"3.Customer"<<endl;
        cout<<"4.Exit"<<endl;
        cin>>choice;

        switch (choice)
        {
        case Display:
        {
            displayShopDetails(shopVegetables);
            break;
        }
        case Shopkeeper:
        {
            ShopKeeper Naveen;
            Naveen.ShopKeeperMenu(shopVegetables,m_numberOfVegetables);
            break;
        }
        case customer:
        {
            vector<Vegetable> selectedVegetables;
            Customer praveen;
            praveen.customerMenu(shopVegetables,selectedVegetables);
            break;
        }
        case Exit:
            return 0;
            break;
        default:
            cout<<"Enter Valid Choice"<<endl;
        }
    }
}

