TEMPLATE = app
CONFIG += console c++17
CONFIG -= app_bundle
CONFIG -= qt

SOURCES += \
        Customer.cpp \
        Shopkeeper.cpp \
        Vegetable.cpp \
        VegetablesShop.cpp \
        main.cpp \
        sqlite3.c

HEADERS += \
    Customer.h \
    Shop.h \
    Shopkeeper.h \
    Vegetable.h \
    VegetablesShop.h\
    sqlite3.h \
    sqlite3ext.h
