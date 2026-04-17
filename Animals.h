#ifndef ANIMALS_H
#define ANIMALS_H
#include <iostream>
#include "Items.h"

using namespace std;

class Animals
{
private:
    string an_name_;
    string an_biome_;
    int an_danger_; 
    Items an_drops_;
    int an_rarity_;

public:
    Animals();//Defalt constructor
    Animals(string name, string biome, int danger, Items drops, int rarity);//Parameterized constructor
    
    //Getters
    string getAnimalName();//Returns animal name
    string getAnimalBiome();//Returns animal biome
    int getAnimalDanger();//Returns animal danger
    Items getAnimalDrops();//Returns animal drops
    int getAnimalRarity();//Returns animal rarity

    //Setters
    void setAnimalName(string name);//Sets animal name
    void setAnimalBiome(string biome);//Sets animal biome
    void setAnimalDanger(int danger);//Sets animal danger
    void setAnimalDrops(Items drops);//Sets animal drops
    void setAnimalRarity(int rarity);//Sets animal rarity 
};
#endif
