#include <iostream>
#include "Items.h"

using namespace std;

Items::Items()//Defalt constructor 
{
    name_ = "Empty";
    edible_ = false;
    health_ = 0;
}

Items::Items(string Ob_name, bool edibility, int health)//Parameterized constructor
{
    name_ = Ob_name;
    edible_ = edibility;
    health_ = health;
}

string Items::getItemName()//Returns item name 
{
    return name_;
}
bool Items::getItemEdibility()//Returns item edibility 
{
    return edible_;
}
int Items::getItemHealth()//Returns item health  
{
    return health_;
}

//Getters

void Items::setItemName(string it_name)//Sets item name
{
    name_ = it_name;
}
void Items::setItemEdibility(bool it_edibility)//Sets item edibility 
{
    edible_ = it_edibility;
}
void Items::setItemHealth(int it_health)//Sets item health 
{
    health_ = it_health;
}
