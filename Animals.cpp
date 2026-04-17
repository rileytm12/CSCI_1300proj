#include <iostream>
#include "Items.h"
#include "Animals.h"

using namespace std;

Animals::Animals()//Defalt constructor 
{
    an_name_ = "";
    an_biome_ = 'E';
    an_danger_ = 0; 
    an_drops_ = Items();
    an_rarity_ = 0;
}
Animals::Animals(string name, string biome, int danger, Items drops, int rarity)//Parameterized constructor
{
    an_name_ = name;
    an_biome_ = biome;
    an_danger_ = danger; 
    an_drops_ = drops;
    an_rarity_ = rarity;
}
    
//Getters
string Animals::getAnimalName()//Returns animal name
{
    return an_name_;
}
string Animals::getAnimalBiome()//Returns animal biome
{
    return an_biome_;
}
int Animals::getAnimalDanger()//Returns animal danger
{
    return an_danger_;
}
Items Animals::getAnimalDrops()//Returns animal drops in items
{
    return an_drops_;
}
int Animals::getAnimalRarity()//Returns animal rarity 
{
    return an_rarity_;
}

//Setters
void Animals::setAnimalName(string name)//Sets animal name
{
    an_name_ = name;
}
void Animals::setAnimalBiome(string biome)//Sets animal biome
{
    an_biome_ = biome;
}
void Animals::setAnimalDanger(int danger)//Sets animal danger
{
    an_danger_ = danger;
}
void Animals::setAnimalDrops(Items drops)//Sets animal drops
{
    an_drops_ = drops;
}
void Animals::setAnimalRarity(int rarity)//Sets animal rarity
{
    an_rarity_ = rarity;
}
