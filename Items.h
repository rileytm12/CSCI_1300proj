#ifndef ITEMS_H
#define ITEMS_H
#include <iostream>
#include <vector>

using namespace std;

class Items
{
private:
    string name_;
    bool edible_;
    int health_;

public:
    Items();//Defalt constructor
    Items(string Ob_name, bool edibility, int health);//Parameterized constructor

    //Getters 
    string getItemName();//Returns item name 
    bool getItemEdibility();//Returns item edibility  
    int getItemHealth();//Returns item health  

    //Setters
    void setItemName(string it_name);//Sets item name
    void setItemEdibility(bool it_edibility);//Sets item edibility 
    void setItemHealth(int it_health);//Sets item health 
};
#endif
