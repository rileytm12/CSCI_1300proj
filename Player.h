#ifndef PLAYER_H
#define PLAYER_H
#include <iostream>
#include <vector>
#include "Items.h"

using namespace std;

class Player
{
private:
    int hunger_; 
    double day_;//Day is a double so it can go up by increments 
    int energy_;
    Items inventory[10];

public:
    Player();//Defalt constructor
    Player(int hunger, double day, int energy);//Parameterized constructor

    //Getters 
    int getHunger();//Return hunger
    double getDay();//Return day
    int getEnergy();//Return energy
    Items getInventoryAt(int index);//Return inventory at a index 
    Items getInventoryByName(string inventory_name);//Return inventory by a name 

    //Setters
    void setHunger(int health);//Set player hunger 
    void setDay(double day);//Set player day 
    void setEnergy(int energy);//Set player energy 
    void setInventoryAt(int id, Items it);//Set player inventory at an index  
    
    //Modifiers 
    void modHunger(int health);//Adds a value to health 
    void modDay(double day);//Adds a value to day 
    void modEnergy(int energy);//Adds a value to energy 
    void removeInventory(string name_to_remove);//Removes one item with the desired name
    void addInventory(Items item_to_add);//Adds an item into inventory 

    //Other
    bool checkWin(bool exit_found);//Checks if the player in on the exit 
    bool chackDeath();//Checks of the player is dead
    void rest();//Calculates the chances of reasting 
    void showInventory();//Outputs inventory 
    int numWeapons();//Gets the number of wapons

};
#endif
