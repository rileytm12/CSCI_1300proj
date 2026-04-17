#include <iostream>
#include <fstream> 
#include <vector>
#include "Game.h"
#include "Items.h"
#include "split.h"

using namespace std;

Game::Game()//Defalt constructor
{
    allItems.clear();//Clears all the items 
}

int Game::readAll()//Runs readItems, readAnimals, and readPlants
{
    int it = readItems();
    int an = readAnimals();
    int pl = readPlants();

    return it + an + pl; //Returns the total nubmer read things 
}

/*
readItems function 
* Looks through a txt file
* Uses the split function to split each line into an array 
* Populates an array with all the items in the games
*/
int Game::readItems()
{
    //Define variables
    int num_splits;
    string split_item[3];
    string line;

    ifstream in_file; //Opens the file
    in_file.open("Items.txt");
    
    if(!in_file.is_open())//Checks that the file can be opened
    {
        return -1;
    }
    
    while (getline(in_file, line))//Loops through each line of the file
    {
       
        if (line.length() == 0 || line.at(0) == '/') //Checks that the line is not empty
        {
        }
        else
        {   
            int num_splits = split(line, ',', split_item, line.length());//Gets the return value from the split function
            
            if (num_splits == 3)//Checks that the number of splits is valid 
            {
                Items temp = Items(split_item[0], stoi(split_item[1]), stoi(split_item[2]));//Creates an item with the split up line
                
                allItems.push_back(temp);//Adds the item to the allItems vector
                num_items++;
            }
        }
    }
    
    in_file.close();//Closes the file
    
    return num_items;//Returns the number of items read
}
/*
getItemsByName
* Loops through the items vector 
* If it finds an item with the desired name it will return it
* If not it will return an empty item
*/
Items Game::getItemsByName(string name)
{
    for (int i = 0; i < allItems.size(); i++)//Loops throught the vector 
    {
        if (allItems[i].getItemName() == name)//If it finds an item with the desired name
        {
            return allItems[i];//Return the item
        }
    }
    return Items();//return an empty item
}

/*
readAnimals function 
* Looks through a txt file
* Uses the split function to split each line into an array 
* Populates an array with all the animals in the games
*/
int Game::readAnimals()
{

    //Define variables    
    int num_splits;
    string split_item[5];
    string line;
    Items temp_items;

    
    ifstream in_file;//Opens the file
    in_file.open("Animals.txt");
    
    if(!in_file.is_open())//Checks that the file can be opened
    {
        return -1;
    }
    
    while (getline(in_file, line))//Loops through each line of the file
    {
       
        if (line.length() == 0 || line.at(0) == '/')//Checks that the line is not empty
        {
        }
        else
        {   
            
            int num_splits = split(line, ',', split_item, line.length());//Gets the return value from the split function
            
            if (num_splits == 5)//Checks that the number of splits is valid 
            {
                //Changes the strings from the split function into the required type
                Items temp_items = getItemsByName(split_item[3].substr(1,split_item[3].length()));//Uses getItemsByName to find the item the animal drops 
                int temp_danger = stoi(split_item[2]);
                int temp_rarity = stoi(split_item[4]);

                Animals temp = Animals(split_item[0], split_item[1], temp_danger, temp_items, temp_rarity);//Creates an animal with the split variables 

                allAnimals.push_back(temp);//Adds the animal to allAnimals vector

                num_animals++;//Returns the nnumber of animals read
            }

        }

    }
    
    in_file.close();//Closes the file
    
    return num_animals;//Returns 
}

/*
readPlants function 
* Looks through a txt file
* Uses the split function to split each line into an array 
* Populates an array with all the animals in the games
*/
int Game::readPlants()
{

    //Define variables
    int num_splits;
    string split_item[4];
    string line;
    Items temp_items;

   
    ifstream in_file;
    in_file.open("Plants.txt");//Opens the file
    
    if(!in_file.is_open())//Checks that the file can be opened
    {
        return -1;
    }
    
    while (getline(in_file, line))//Loops through each line of the file
    {
        
        if (line.length() == 0 || line.at(0) == '/')//Checks that the line is not empty
        {
        }
        else
        {   
            
            int num_splits = split(line, ',', split_item, line.length());//Gets the return value from the split function
            
            if (num_splits == 4)//Checks that the number of splits is valid 
            {

                Items temp_items = getItemsByName(split_item[2].substr(1,split_item[2].length()));//Uses getItemsByName to find the item the plant drops 
                int temp_rarity = stoi(split_item[3]);

                Plants temp = Plants(split_item[0], split_item[1], temp_items, temp_rarity);//Creates an plant with the split up line
                
                allPlants.push_back(temp);//Adds the plant to allPlant vector 

                num_plants++;
            }

        }

    }
    
    in_file.close();//Closes the file
    
    return num_plants;//Returns the number of plants read
}

//Gets an animal by name
Animals Game::getAnimals(string animal_name)
{
    for (int i = 0; i < num_animals; i++)//Loops throught the animal vector 
    {
        if (allAnimals[i].getAnimalName() == animal_name)//If the animal matches the desired name
        {
            return allAnimals[i];//return the animal 
        }
    }
    return Animals();//If it is not found, return an empty animal 

}
//Gets an animal by name
Plants Game::getPlants(string plant_name)
{
    for (int i = 0; i < num_plants; i++)//Loops throught the plant vector 
    {
        if (allPlants[i].getPlantName() == plant_name)//If the plant matches the desired name
        {
            return allPlants[i];//return the plant 
        }
    }
    return Plants();//If it is not found, return an empty plant 
}

//Gets one animal from a certain biome
Animals Game::getAnimalsAtBiome(char player_biome)
{
    int rand_num = (rand() % 100) + 1;//Gets a random number between 1 and 100
    for (int i = 0; i < num_animals; i++)//Loops throught the animal vector
    {
        if (allAnimals[i].getAnimalBiome()[0] == player_biome || allAnimals[i].getAnimalBiome()[1] == player_biome)//Checks if the animal is in the biome 
        {
            if (rand_num >= allAnimals[i].getAnimalRarity())//Check if the random number coresponds with the rarity of the animal 
            {
                return allAnimals[i];//Returns the animal 
            }
        }
    }
    return Animals();//Returns an empty animal if one could not be found 
}

//Gets one plant from a certain biome
Plants Game::getPlantsAtBiome(char player_biome)
{
    int rand_num = (rand() % 100) + 1;//Gets a random number between 1 and 100
    for (int i = 0; i < num_plants; i++)//Loops throught the plant vector
    {
        if (allPlants[i].getPlantBiome()[0] == player_biome || allPlants[i].getPlantBiome()[1] == player_biome)//Checks if the plant is in the biome 
        {
            if (rand_num >= allPlants[i].getPlantRarity())//Check if the random number coresponds with the rarity of the plant
            {
                return allPlants[i];//Returns the plant
            }   
        }
    }
    return Plants();//Returns an empty plant if one could not be found 
}

/*
fightAnimal
* Calculates the danger of an animal 
* Fills a vector of numbers 
* Prompt user for a number 
* Checks if the number is one of the numbers to avoid 
* Returns an item 
*/
Items Game::fightAnimal(Animals encountered_animal, int num_weapons)
{
    int fight_choice;
    int danger = encountered_animal.getAnimalDanger() - num_weapons;//Takes the danger of the animal and subtracts one for each weapon the player has
    if (danger <= 0)//Makes sure the danger does not go lower than 1
    {   
        danger = 1;
    }
    cout << "Danger: "<< danger << endl;//Take out////////////////////////////////////
    
    int counter = 0;
    vector<int> numToAvoid;
    for (int i = 0; i < danger; i++)//Fills the numToAvoid vector with the desired number of numbers
    {
        int rand_num = (rand() % 10) + 1;//Random number between 1 and 10
        
        if (numToAvoid.size() > 0)//If there are more than 1 elements in the vector
        {
            for (int j = 0; j < numToAvoid.size(); j++)//Loops throught the vector
            {
                int temp = numToAvoid.at(j);
                if (rand_num == temp)//Counts if the random number is already in the array 
                {
                    counter++;
                }
            }

            if (counter == 0)//If it doesen't match any other number in the vector 
            {
                numToAvoid.push_back(rand_num);//Adds the number
            } 
            else//If the number already exists in the vector 
            {
                i--;//Tries again 
                counter = 0;
            }
        }
        else //If there are 0 elements in the vector
        {
            numToAvoid.push_back(rand_num);//Adds a random number 
        }
    }

    bool bool_check = false;
    while (bool_check == false)//While loop for the user input 
    {
        cout << "You have encountered a " << encountered_animal.getAnimalName() << endl;//Outputs the options to the user
        cout << "Pick a number from 1 to 10." << endl;
        cin >> fight_choice;

        if (cin.fail())//Checks that the input is a valid type
        {
            cin.clear(); 
            cin.ignore(100, '\n');
        }
        if (fight_choice > 10 || fight_choice < 1)//Checks that the input is outside the right bounds 
        {
            cout << "Invalid input" << endl;
        }
        else
        {
            int num_matches = 0;
            for (int k = 0; k < danger; k++)//Loops throught the numToAvoid vector and checks if the inputed number matches with one in the vector
            {
                if (fight_choice == numToAvoid.at(k))
                {
                    num_matches++;
                }
            }
            if (num_matches == 0)//If there are no matches
            {
                cout << "Fair go mate. You got some " << encountered_animal.getAnimalDrops().getItemName() << endl;
                return encountered_animal.getAnimalDrops();//Return the item from the animal 
            }
            cout << "Unlucky mate. Pesky bastard got the better of you." << endl;//If there are matches 

            bool_check = true;//Exits the while loop
        }
    }
    return Items();//Return an empty item if you did kill the animal
}

/*
foragePlants
* Calulates the chance of getting a stick 
*/
Items Game::foragePlants(Plants encountered_plant)
{
    int rand_num = (rand() % 10) + 1;//Random number between 1 an 10
    
    if (rand_num > 8)//If the random number is > 18 (20% chance) you will get a stick
    {
        cout << "You go foraging and found a stick" << endl;
        
        return getItemsByName("Sticks");//Returns sticks
    }
    else//If you don't get a stick 
    {
        cout << "You go foraging and found " << encountered_plant.getPlantName() << "." << endl; 
        cout << "You got " << encountered_plant.getPlantDrops().getItemName() << "." << endl;

        return encountered_plant.getPlantDrops();//Returns the plants drops that you encountered 
    }
}
