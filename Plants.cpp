#include <iostream>
#include "Items.h"
#include "Plants.h"

using namespace std;

Plants::Plants()//Defalt constructor 
{
    pl_name_ = "";
    pl_biome_ = 'E';
    pl_drops_ = Items();
    pl_rarity_ = 0;
}
Plants::Plants(string name_, string biome_, Items drops_, int rarity_)//Parameterized constructor
{
    pl_name_ = name_;
    pl_biome_ = biome_;
    pl_drops_ = drops_;
    pl_rarity_ = rarity_;
}

//Getters
string Plants::getPlantName()//Gets plant name
{
    return pl_name_;

}
string Plants::getPlantBiome()//Gets plant biome
{
    return pl_biome_;

}
Items Plants::getPlantDrops()//Gets plant drops
{
    return pl_drops_;
}

int Plants::getPlantRarity()//Gets plant rarity 
{
    return pl_rarity_;
}

//Setters
void Plants::setPlantName(string name)//Sets plant name
{
    pl_name_ = name;
}
void Plants::setPLantBiome(string biome)//Sets plant biome
{
    pl_biome_ = biome;
}
void Plants::setPlantDrops(Items drops)//Sets plant drops
{
    pl_drops_ = drops;
}
void Plants::setPlantRarity(int rarity)//Sets plant rarity 
{
    pl_rarity_ = rarity;
}
