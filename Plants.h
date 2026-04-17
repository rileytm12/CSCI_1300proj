#ifndef PLANTS_H
#define PLANTS_H
#include <iostream>
#include "Items.h"

using namespace std;

class Plants
{
private:
    string pl_name_;
    string pl_biome_;
    Items pl_drops_;
    int pl_rarity_;

public:
    Plants();//Defalt constructor
    Plants(string pl_name, string pl_biome, Items pl_drops, int pl_rarity);//Parameterized constructor
    
    // Getters 
    string getPlantName();//Returns plant name
    string getPlantBiome();//Returns plant biome
    Items getPlantDrops();//Returns plant drops
    int getPlantRarity();//Returns plant rarity

    //Setters
    void setPlantName(string name);//Sets plant name 
    void setPLantBiome(string biome);//Sets plant biome
    void setPlantDrops(Items drops);//Sets plant drops 
    void setPlantRarity(int rarity);//Sets plant rarity  

};
#endif
