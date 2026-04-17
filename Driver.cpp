#include <iostream>
#include "Items.h"
#include "Plants.h"
#include "Animals.h"
#include "Player.h"
#include "Map.h"
#include "Game.h"

using namespace std;

int main()
{
    srand((unsigned int)time(0));//Gets a new random number every time
    
    //Declare classes 
    Player P1 = Player();
    Map Map;
    Game G1;

    G1.readAll();//Reads all the items, plants, and animlas

    char char_choice;

    while (char_choice != 'y' || char_choice != 'n')//Intro while loop to 
    {
        cout << "Welcome to Australia Craft!" << endl;
        cout << "Creators ↣ Tahn and Riley" << endl;
        cout << "Would you like to play? (y/n)" << endl;

        cin >> char_choice;
        switch (char_choice)
        {
        case 'y':
            cout << "----------------------------------------------------------------------------------------------------------" << endl;
            cout << "| G'day mate it seems you are stranded in the land down under you must find some help in order to escape.| " << endl;
            cout << "| To find help you must travel while being mindful of your hunger and energy.                            |" << endl;
            cout << "| Now go have a bloody good time exploring the wild outback!                                             |" << endl;
            cout << "----------------------------------------------------------------------------------------------------------" << endl;

            char main_choice;
            while (main_choice != '6')
            {
                //variables
                int in_choice = 0; 
                char map_choice = 'p';
                char food_choice = 0;
                char craft_choice = 0;
                char rest_choice = 'p';
                string biome;
                int stick_count = 0;
                int string_count = 0;
                int bone_count = 0;
                
                if (Map.getPlayerBiome() == 'F')
                {
                    biome = "Forest";
                }
                if (Map.getPlayerBiome() == 'W')
                {
                    biome = "Wetlands";
                }
                if (Map.getPlayerBiome() == 'D')
                {
                    biome = "Desert";
                }
                if (Map.getPlayerBiome() == 'P')
                {
                    biome = "Plains";
                }

                if (P1.chackDeath() == true)//Check if the player is dead
                {
                    return 0;
                }

                cout << "-------------" << endl;
                cout << "| Day: " << P1.getDay() << endl;
                cout << "| Hunger: " << P1.getHunger() << endl;
                cout << "| Energy: " << P1.getEnergy() << endl;
                cout << "| Biome: " << biome << endl;
                cout << "-------------" << endl;
                cout << "What would you like to do?" << endl;
                cout << "1. Inventory" << endl;
                cout << "2. Travel" << endl;
                cout << "3. Find Food" << endl;
                cout << "4. Craft" << endl;
                cout << "5. Rest" << endl;
                cout << "6. Quit Game" << endl;
                cin >> main_choice;
            
                switch (main_choice)
                {
                case '1':
                    
                    while (in_choice != 11)
                    {
                        P1.showInventory();
                    
                        cout << "| 11. Back |" << endl;
                        cout << "Select an item" << endl;
                        cin >> in_choice;
                            if (cin.fail())
                            {
                                cin.clear(); 
                                cin.ignore(100, '\n');
                            }
                            if (in_choice > 11 || in_choice < 1)
                            {
                                cout << "Invalid input" << endl;
                            }
                            else if (P1.getInventoryAt(in_choice - 1).getItemName() == "Empty")
                            {
                                cout << "There is no item in this spot." << endl;
                            }
                            else if (in_choice == 11)//Exits the inventory 
                            {
                            }
                            else
                            {
                                char in_it_choice = 'f';
                                while (in_it_choice != 'b')
                                {
                                    cout << "------------------------------------" << endl;
                                    cout << "| Do you want to eat or drop this. |" << P1.getInventoryAt(in_choice - 1).getItemName() << "?" << endl;
                                    cout << "| (e) eat, (d) drop, (b) back.     |" << endl;
                                    cout << "------------------------------------" << endl;
                                    cin >> in_it_choice;
                                
                                    if (in_it_choice == 'e')
                                    {
                                        if (P1.getInventoryAt(in_choice - 1).getItemEdibility() == 1)
                                        {
                                            
                                            P1.modHunger(P1.getInventoryAt(in_choice - 1).getItemHealth());
                                            
                                            P1.removeInventory(P1.getInventoryAt(in_choice - 1).getItemName());
                                            in_it_choice = 'b';
                                        }
                                        else 
                                        {
                                            cout << "You can't eat this." << endl;
                                            in_it_choice = 'b';
                                        }
                                    }
                                    else if (in_it_choice == 'd')
                                    {
                                        char drop_choice = 'p';
                                        while (drop_choice != 'n')
                                        {
                                            cout << "Are you sure you want to drop this " << P1.getInventoryAt(in_choice - 1).getItemName() << "? (y/n)" << endl;
                                            cin >> drop_choice;
                                            if (drop_choice == 'y')
                                            {
                                                cout << "You have dropped " << P1.getInventoryAt(in_choice - 1).getItemName() << endl;
                                                P1.removeInventory(P1.getInventoryAt(in_choice - 1).getItemName());
                                                drop_choice = 'n';
                                            }
                                            else if (drop_choice == 'n')
                                            {
                                                drop_choice = 'n';
                                            }
                                            else
                                            {
                                                cout << "Invalid input" << endl;
                                            }
                                        }
                                        in_it_choice = 'b';
                                    }
                                    else if (in_it_choice == 'b')
                                    {

                                    }
                                    else 
                                    {
                                        cout << "Invalid input" << endl;
                                    }
                                }

                                in_choice = 11;//Exits the loop
                            }

                    }
                    break;
                
                case '2':
                    
                    Map.displayMap();
                    
                    while (map_choice != 'b')
                    {
                        cout << "----------------------------------------------------------------------------------" << endl;
                        cout << "| Use (w) to move up, (a) to move left, (s) to move down, and (d) to move right. |" << endl; 
                        cout << "| But think before you move it will take hunger and energy!                      |" << endl;
                        cout << "| Which way do you want to go? (Enter b to go back to the menu)                  |" << endl;
                        cout << "----------------------------------------------------------------------------------" << endl;
                        cin >> map_choice;
                        //int end_check = 0;
                        switch (map_choice)
                        {
                        case 'w':
                            Map.move(map_choice);
                            Map.displayMap();
                            
                            P1.modDay(0.25);
                            P1.modHunger(-10);
                            P1.modEnergy(-10);

                            map_choice = 'b';
                            break;
                        
                        case 'a':
                            Map.move(map_choice);
                            Map.displayMap();
                            
                            P1.modDay(0.25);
                            P1.modHunger(-10);
                            P1.modEnergy(-10);

                            map_choice = 'b';
                            break;

                        case 's':
                            Map.move(map_choice);
                            Map.displayMap();
                            
                            P1.modDay(0.25);
                            P1.modHunger(-10);
                            P1.modEnergy(-10);

                            map_choice = 'b';
                            break;
                        
                        case 'd':
                            Map.move(map_choice);
                            Map.displayMap();
                            
                            P1.modDay(0.25);
                            P1.modHunger(-10);
                            P1.modEnergy(-10);

                            map_choice = 'b';
                            break;
                        
                        case 'b':
                            
                            continue;
                            break;
                            
                        default:
                            cout << "Invalid Input." << endl;

                            break;
                        }
                        if (P1.checkWin(Map.isPlayerOnExit()) == true)
                        {
                            return 0;
                        }

                    }
                    break;

                case '3'://Find food
                    
                    while (food_choice != '3')
                    {
                        cout << "---------------------------------------------" << endl;
                        cout << "| How would you like to get some grub mate? |" << endl;
                        cout << "---------------------------------------------" << endl;
                        cout << "1. Hunt" << endl;
                        cout << "2. Forage" << endl;
                        cout << "3. Back" << endl;
                        cin >> food_choice;

                        Animals temp_animal = G1.getAnimalsAtBiome(Map.getPlayerBiome());
                        Plants temp_plant = G1.getPlantsAtBiome(Map.getPlayerBiome());

                        if (food_choice == '1')
                        {
                            // Hunt 
                            Items temp_animal_item = G1.fightAnimal(temp_animal, P1.numWeapons());
                            if (temp_animal_item.getItemName() == "Empty")
                            {                                
                            }
                            else 
                            {
                                P1.addInventory(temp_animal_item);
                            }

                            P1.modDay(0.25);
                            P1.modHunger(-15);
                            P1.modEnergy(-15);

                            food_choice = '3';
                        
                        }
                        else if (food_choice == '2')
                        {
                            // Forage
                            Items temp_plant_item = G1.foragePlants(temp_plant);
                            
                            P1.addInventory(temp_plant_item);
                            
                            P1.modDay(0.25);
                            P1.modHunger(-15);
                            P1.modEnergy(-15);

                            food_choice = '3';
                        }
                        else if (food_choice == '3')
                        {    
                            continue;
                            break;
                        }
                        else 
                        {
                            cout << "Invalid input" << endl;
                        }
                    }
                    break;
                case '4'://Crafting
                    
                    while (craft_choice != '5')
                    {
                        /*
                        Knife, 0, 0  // 1 Bones
                        Bow and Arrow, 0, 0  // 1 Stick, 1 String
                        Spear, 0, 0  // 2 Bones, 1 String
                        Shelter, 0, 0  // 3 Sticks
                        */
                        cout << "------------------------------" << endl;    
                        cout << "| What do you want to craft? |" << endl;
                        cout << "------------------------------" << endl;    
                        cout << "1. Shelter (3 sticks)" << endl;
                        cout << "2. Club (1 bone, 1 string)" << endl;
                        cout << "3. Knife (2 bones)" << endl;
                        cout << "4. Boomerang (1 stick, 1 string)" << endl;
                        cout << "5. back" << endl;
                        cin >> craft_choice;    

                        switch (craft_choice)
                        {
                        case '1'://Craft Shelter
                            for (int i = 0; i < 10; i++)
                            {
                                if (P1.getInventoryAt(i).getItemName() == "Sticks")
                                {
                                    stick_count++;
                                }
                            }
                            if (stick_count >= 3)
                            {
                                P1.removeInventory("Sticks");
                                P1.removeInventory("Sticks");
                                P1.removeInventory("Sticks");
                                P1.addInventory(G1.getItemsByName("Shelter"));
                                cout << "You just crafted a Shelter!" << endl;
                                stick_count = 0;
                            }
                            else
                            {
                                cout << "You don't have enought sticks." << endl;
                                stick_count = 0;
                            }

                            craft_choice = '5';
                            break;
                        
                        case '2'://Craft Club
                            for (int i = 0; i < 10; i++)
                            {
                                if (P1.getInventoryAt(i).getItemName() == "String")
                                {
                                    string_count++;
                                }
                                if (P1.getInventoryAt(i).getItemName() == "Bones")
                                {
                                    bone_count++;
                                }
                            }
                            if (string_count >= 1 && bone_count >= 1)
                            {
                                P1.removeInventory("String");
                                P1.removeInventory("Bone");
                                P1.addInventory(G1.getItemsByName("Club"));
                                cout << "You just crafted a Club!" << endl;
                                string_count = 0;
                                bone_count = 0;
                            }
                            else
                            {
                                cout << "You don't have enought ";
                                if (stick_count == 0)
                                {
                                    cout << "string";
                                }
                                if (string_count == 0 && bone_count == 0)
                                {
                                    cout << " and ";
                                }
                                if (bone_count == 0)
                                {
                                    cout << "bones";
                                }
                                cout << "." << endl;
                                string_count = 0;
                                bone_count = 0;
                            }

                            craft_choice = '5';
                            break;
                        
                        case '3'://Craft Knife
                            for (int i = 0; i < 10; i++)
                            {
                                if (P1.getInventoryAt(i).getItemName() == "Bones")
                                {
                                    bone_count++;
                                }
                            }
                            if (bone_count >= 2)
                            {
                                P1.removeInventory("Bones");
                                P1.removeInventory("Bones");
                                P1.addInventory(G1.getItemsByName("Knife"));
                                cout << "You just crafted a Knife!" << endl;
                                bone_count = 0;
                            }
                            else
                            {
                                cout << "You don't have enought bones." << endl;
                                bone_count = 0;
                            }

                            craft_choice = '5';

                            break;

                        case '4'://Craft Boomerang
                            for (int i = 0; i < 10; i++)
                            {
                                if (P1.getInventoryAt(i).getItemName() == "Sticks")
                                {
                                    stick_count++;
                                }
                                if (P1.getInventoryAt(i).getItemName() == "String")
                                {
                                    string_count++;
                                }
                            }
                            if (stick_count >= 1 || string_count >= 1)
                            {
                                P1.removeInventory("String");
                                P1.removeInventory("Sticks");
                                P1.addInventory(G1.getItemsByName("Boomerang"));
                                cout << "You just crafted a Boomerang!" << endl;
                                stick_count = 0;
                                string_count = 0;
                            }
                            else
                            {
                                cout << "You don't have enought ";
                                if (stick_count == 0)
                                {
                                    cout << "stick";
                                }
                                if (string_count == 0 && string_count == 0)
                                {
                                    cout << " and ";
                                }
                                if (string_count == 0)
                                {
                                    cout << "string";
                                }
                                cout << "." << endl;
                                string_count = 0;
                                stick_count = 0;
                            }

                            craft_choice = '5';

                            break;
                        case '5'://Exit

                            break;

                        default:
                            cout << "Invalid input" << endl;
                        }
                    }
                    break;
                case '5'://Rest
                    while (rest_choice != 'n')
                    {
                        cout << "------------------------------" << endl;
                        cout << "| Do you want to rest? (y/n) |" << endl;
                        cout << "------------------------------" << endl;
                        cin >> rest_choice;

                        switch (rest_choice)
                        {
                        case 'y':
                            P1.rest();//Calls the rest function 

                            //P1.modDay(0.5);
                            P1.modHunger(-5);
                            
                            rest_choice = 'n';//Gets out of the while loop
                            break;

                        case 'n':
                            continue;//back
                            break;
                        
                        default:
                            cout << "Invalid input" << endl;
                            break;
                        }
                    }
                    break;

                case '6'://Exits game
                    cout << "Thank you for playing mate!" << endl;
                    return 0;

                
                default:
                    cout << "Invalid input" << endl;
                }
            }
        
        case 'n':
            return 0;
        
        default:
            cout << "Invalid input" << endl;
        }
    }

}
