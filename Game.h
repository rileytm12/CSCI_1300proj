#ifndef GAME_H
#define GAME_H
#include <iostream>
#include <vector>
#include "Items.h"
#include "Animals.h"
#include "Plants.h"

using namespace std;

class Game
{
private:

    int num_items = 0;//Number of items 
    int num_plants = 0;//Number of plants 
    int num_animals = 0;//Number of animals 

    //Contains all the items in the game
    vector<Items> allItems; 
    
    //Contains all the animals in the game
    vector<Animals> allAnimals;

    //Contains all the plants in the game
    vector<Plants> allPlants;

public:

    Game();//Defalt constructor

    int readAll();//Runs readItems, readAnimals, and readPlants
    int readItems();//Reads all the items in to its vector 
    int readAnimals();//Reads all the animals in to its vector 
    int readPlants();//Reads all the plants in to its vector 

    //Getters
    Items getItemsByName(string name);//Gets an item in allItems by name
    Animals getAnimals(string animal_name);//Gets an animal in allAnimals by name
    Plants getPlants(string plant_name);//Gets a plant in allPlants by name

    Animals getAnimalsAtBiome(char player_biome);//Gets one animal from a certain biome
    Plants getPlantsAtBiome(char player_biome);//Gets one plant from a certain biome

    Items fightAnimal(Animals encountered_animal, int num_weapons);//Runs the process of fighting an animal and returns the item you get
    Items foragePlants(Plants encountered_plant);//return an item from foraging 
};  
#endif
