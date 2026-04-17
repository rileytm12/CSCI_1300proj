#include <iostream>
#include <fstream> 
#include "Player.h"
#include "Items.h"
//#include "split.h"

using namespace std;

Player::Player()//Defalt constructor
{
    hunger_ = 100; 
    day_ = 0;
    energy_ = 100;

    for (int i = 1; i < 10; i++)
    {
        inventory[i] = Items();
    }
    
}
Player::Player(int hunger, double day, int energy)//Parameterized constructor
{
    hunger_ = hunger; 
    day_ = day;
    energy_ = energy;
}

//Getters 

int Player::getHunger()//Return hunger
{
    return hunger_;
}
double Player::getDay()//Return day
{
    return day_;
}
int Player::getEnergy()//Return energy
{
    return energy_;
}

Items Player::getInventoryAt(int index)//Return inventory at a index 
{
    if (index <= 9 && index >= 0)//Checks that number is valid
    {
        return inventory[index];
    }
    else 
    {
        cout << "Invalid input" << endl;  
    }
    return Items();
}
Items Player::getInventoryByName(string inventory_name)//Return inventory by a name 
{
    for (int i = 0; i < 10; i++)//Loops through the inventory 
    {
        if (inventory[i].getItemName() == inventory_name)//Return Item if it matches the name
        {
            return inventory[i];
        }
    }
    return Items();//If not, return an empty item
}

//Setters

void Player::setHunger(int health)//Set player hunger 
{
    //Makes sure hunger does not go over 100 or under 0
    if (health > 100)
    {
        hunger_ = 100;
    }
    if (health < 0)
    {
        hunger_ = 0;
    }
    else
    {
    hunger_ = health; 
    }
}

void Player::setDay(double day)//Set player day 
{
    day_ = day;
}

void Player::setEnergy(int energy)//Set player energy 
{
    //Makes sure energy does not go over 100 or under 0
    if (energy > 100)
    {
        energy_ = 100;
    }
    else if (energy < 0)
    {
        energy_ = 0;
    }
    else
    {
        energy_ = energy;
    }

}   

void Player::setInventoryAt(int id, Items it)//Set player inventory at an index  
{
    //Uses the setItemName, setItemEdibility, and setItemHealth
    inventory[id].setItemName(it.getItemName());
    inventory[id].setItemEdibility(it.getItemEdibility());
    inventory[id].setItemHealth(it.getItemHealth());
}

//Modifiers
void Player::modHunger(int health)//Adds a value to health 
{
    hunger_ += health; 
    //Makes sure hunger does not go over 100 or under 0
    if (hunger_ > 100)
    {
        hunger_ = 100;
    }
    if (hunger_ < 0)
    {
        hunger_ = 0;
    }
}
void Player::modDay(double day)//Adds a value to day 
{
    day_ += day;
}
void Player::modEnergy(int energy)//Adds a value to energy 
{
    energy_ += energy; 
    //Makes sure energy does not go over 100 or under 0
    if (energy_ > 100)
    {
        energy_ = 100;
    }
    if (energy_ < 0)
    {
        energy_ = 0;
    }
}

/*
removeInventory
* Removes an item from the inventory by name
* Replaces it with an empty item
*/
void Player::removeInventory(string name_to_remove)
{
    for (int i = 0; i < 10; i++)
    {
        if (inventory[i].getItemName() == name_to_remove)//If the name matches 
        {
            inventory[i] = Items();
            break;
        }
    }
}

/*
addInventory
* Checks if there is an empty space in the inventory 
* If its is full, ask if the player wants to drop an item in their inventory 
* Adds an item to the inventory 
*/
void Player::addInventory(Items item_to_add)
{
    int count = 0;
    char drop_choice = 'p';
    int inventory_drop_choice = 0;
    for (int i = 0; i < 10; i++)//counts the number of free inventory spots
    {
        if (inventory[i].getItemName() == "Empty")
        {
            count++;
        }
    }

    if (count == 0)//If there are no free places
    {
        while (drop_choice != 'n')
        {
            cout << "-----------------------------------------------" << endl;
            cout << "| Your inventory is full!                     |" << endl;
            cout << "| Do you want to drop an item you have? (y/n) |" << endl;//Output options 
            cout << "-----------------------------------------------" << endl;
            cin >> drop_choice;
            if (drop_choice == 'y')//If the player wants to drop an item 
            {
                while (inventory_drop_choice != 11)
                {
                    showInventory();
                    cin >> inventory_drop_choice;
                    if (cin.fail())//Checks that the input is a type 
                    {
                        cin.clear(); 
                        cin.ignore(100, '\n');
                    }
                    if (inventory_drop_choice > 11 || inventory_drop_choice < 1)//Checks that the input is valid 
                    {
                        cout << "Invalid input" << endl;
                    }
                    else if (inventory_drop_choice == 11)
                    {
                    }
                    else 
                    {
                        setInventoryAt(inventory_drop_choice - 1, Items());//Remove selected item from inventory 
                        
                        inventory_drop_choice = 11;
                    }
                }
                drop_choice = 'n';
            }
            else if (drop_choice == 'n')//If the player does not want to drop an item
            {

            }
            else //If 'n' or 'y' was not inputed 
            {
                cout << "Invalid input" << endl;
            }
        }
    }

    for (int i = 0; i < 10; i++)//Adds item to inventory 
    {
        if (inventory[i].getItemName() == "Empty")//Adds to an empty spot
        {
            inventory[i] = item_to_add;
            break;
        }
    }

} 

/*
checkWin
* Outputs the end scene 
* Write and reads from a txt file for the high score
*/
bool Player::checkWin(bool exit_found)
{
    if (exit_found == true)
    {
        cout << "-----------------------------------------" << endl;
        cout << "Congratulations you found help! " << endl;
        cout << "It took you " << getDay() << " day(s)" << endl;
        
        ofstream myfile;//Writes to the file
        myfile.open ("high_scores.txt", std::ios_base::app);//Appends the txt file
        myfile << getDay() << endl;//Writes the numbers of days it took
        myfile.close();
        
        ifstream read_file;//Reads from the file
        read_file.open("high_scores.txt");
        if(!read_file.is_open())//Checks of the file is open
        {
            return false;
        }
        string line;
        vector<double> allScores;
        while (getline(read_file, line))//Fills allScores vector with the contents of the txt file
        {
            allScores.push_back(stod(line));
        } 
        read_file.close();
        double high_score = 1000000;
        
        for (int i = 0; i < allScores.size(); i++)//Loops through the vector to finds the high score (lowest number of days)
        {
            if (allScores.at(i) < high_score)
            {
                high_score = allScores.at(i);
            }
        }
        cout << "The high score is: " << high_score << " day(s)" << endl;//Outputs the high score
        cout << "-----------------------------------------" << endl;
        return true;                             
    }
    else 
    {
        return false;
    }

}

bool Player::chackDeath()//Checks if the player is dead 
{
    
    if (getHunger() == 0)//If hunger is 0
    {
        cout << "--------------------------------------------------------" << endl;
        cout << "You died of starvation after surviving " << getDay() << "day(s)." << endl;
        cout << "--------------------------------------------------------" << endl;
        return true;
    }
    else if (getEnergy() == 0)//If energy is 0
    {
        cout << "--------------------------------------------------------" << endl;
        cout << "You died of exhaustion after surviving " << getDay() << " day(s)." << endl;
        cout << "--------------------------------------------------------" << endl;
        return true;
    }
    else
    {
        return false;
    }

}

/*
rest
* Checks if the player has a shelter
* Depending on the shelter there is a different chance they will not get sleep
* Depending on the shelter the player gets a different amount of energy
*/
void Player::rest()
{
    int rand_num = (rand() % 20) + 1;
    if (getInventoryByName("Shelter").getItemName() == "Shelter")//If the player has a shelter
    {
        cout << "------------------------------------------------" << endl;
        cout << "| You set up your shelter and slept the night. |" << endl;
        cout << "------------------------------------------------" << endl;
        modDay(.5); //Adds .5 to day 
        if (rand_num > 19)//1/20 (5%) chance of getting attacked 
        {
            cout << "------------------------------------------------" << endl;
            cout << "| You were attacked by a wild animal at night. |" << endl;
            cout << "| You didn't get any rest.                     |" << endl;
            cout << "------------------------------------------------" << endl;
        }
        else 
        {
            modEnergy(70);//Adds 70 to energy 
        }
    }
    else//If the player does not have a shelter 
    { 
        cout << "---------------------------" << endl;
        cout << "| You sleep on the gound. |" << endl;
        cout << "---------------------------" << endl;
        modDay(.5); //Adds .5 to day 
        if (rand_num > 16)// 4/20 (20%) chance of getting attacked 
        {
            cout << "------------------------------------------------" << endl;
            cout << "| You were attacked by a wild animal at night. |" << endl;
            cout << "| You didn't get any rest.                     |" << endl;
            cout << "------------------------------------------------" << endl;

        }
        else 
        {
            modEnergy(40);//Adds 40 to energy 
        }

    } 
}

/*
showInventory
* Sorts the inventory into three vectors
* Rearanges the inventory
* Outputs the inventory 
*/
void Player::showInventory()
{
    //Vectors 
    vector<Items> edibleInventory;
    vector<Items> nonedibleInventory;
    vector<Items> emptyInventory;
    
    for (int i = 0; i < 10; i++)//Fills 3 vectors with the edible, nonedible, and empty items
    {
        if (getInventoryAt(i).getItemName() == "Empty")//Empty 
        {
            emptyInventory.push_back(getInventoryAt(i));
        }
        else if (getInventoryAt(i).getItemEdibility() == 1)//Edible
        {
            edibleInventory.push_back(getInventoryAt(i));
        }
        else
        {
            nonedibleInventory.push_back(getInventoryAt(i));//Nonedible
        }
    }

    int index = 0;
    cout << "-------------" << endl;
    cout << "| Inventory |" << endl;
    cout << "-------------" << endl;
    cout << "Items:" << endl;
    for (int i = 0; i < nonedibleInventory.size(); i++)//Outputs the nonedible items
    {
        cout << index + 1 << ": " << nonedibleInventory.at(i).getItemName() << endl;
        setInventoryAt(index, nonedibleInventory.at(i));
        index++;
    }
    cout << "Edible Items:" << endl;
    if(edibleInventory.size() == 0)//If there are no nonedible items
    {
        cout << "None" << endl;
    }
    for (int i = 0; i < edibleInventory.size(); i++)//Outputs the edible items
    {
        cout << index + 1 << ": " << edibleInventory.at(i).getItemName() << endl;
        setInventoryAt(index, edibleInventory.at(i));
        index++;
    }
    cout << "Empty Spots:" << endl;
    if(emptyInventory.size() == 0)//If there are no edible items
    {
        cout << "None" << endl;
    }
    for (int i = 0; i < emptyInventory.size(); i++)//Outputs empty spots
    {
        cout << index + 1 << ": " << emptyInventory.at(i).getItemName() << endl;
        setInventoryAt(index, emptyInventory.at(i));
        index++;
    }
}

int Player::numWeapons()//Checks the number of weapons the user has
{
    int count = 0;
    for (int i = 0; i < 10; i++)
    {
        if (inventory[i].getItemName() == "Knife" || inventory[i].getItemName() == "Boomerang" || inventory[i].getItemName() == "Club")//If the player has one of these items 
        {
            count++;//Increase count
        }
    }

    return count;
}
