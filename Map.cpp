#include <iostream>
#include <cstdlib>
#include "Map.h"
#include "Player.h"

using namespace std;

Map::Map()
{
    resetMap();
}

/*
resetMap
* Generates random player and exit location 
* Generates the map at random
* Clear the explored area
*/
void Map::resetMap()
{
    //Generates the player and exit positions
    int player_rand_position_1 = (rand() % 12);
    int player_rand_position_2 = (rand() % 12);

    int exit_rand_position_1 = (rand() % 12);
    int exit_rand_position_2 = (rand() % 12);

    while (player_rand_position_1 == exit_rand_position_1 && player_rand_position_2 == exit_rand_position_2) //Checks that the positions are not the same
    {
        player_rand_position_1 = (rand() % 12);
        player_rand_position_2 = (rand() % 12);

        exit_rand_position_1 = (rand() % 12);
        exit_rand_position_2 = (rand() % 12);
    }
    //Sets the player and exit position 
    player_position_[0] = player_rand_position_1;
    player_position_[1] = player_rand_position_2;

    exit_position_[0] = exit_rand_position_1;
    exit_position_[1] = exit_rand_position_2;
    
    //Randomly generates the map
    for (int x = 0; x < num_rows_; x++)
    {
        for (int y = 0; y < num_cols_; y++)
        {
            int num_biome = (rand() % 4) + 1;//Random number between 1 and 4
            char biome;
            switch (num_biome)//Depending on the randiom number a different biome will spawn 
            {
            case 1:
                biome = 'W';
                break;
            
            case 2:
                biome = 'P';
                break;
            
            case 3:
                biome = 'D';
                break;
            
            case 4:
                biome = 'F';
                break;
            
            default:
                break;
            }
            
            charMap[x][y] = biome;//Fills the charMap        
        } 
    }

    //Clears the explored area
    for (int x = 0; x < num_rows_; x++)
    {
        for (int y = 0; y < num_cols_; y++)
        {
            Explored[x][y] = false;
        }
    }

    Explored[player_rand_position_1][player_rand_position_2] = true;
}

//Getters
int Map::getPlayerRow()//Returns player row
{
    return player_position_[0];
}
int Map::getPlayerCol()//Returns player column
{
    return player_position_[1];
}
int Map::getExitRow()//Return exit row
{
    return exit_position_[0];
}
int Map::getExitCol()//Return exit column
{
    return exit_position_[1];
}
char Map::getPlayerBiome()//Return player biome
{
    return charMap[player_position_[0]][player_position_[1]];
}
int Map::getNumMoves()//Return number of moves
{
    return numMoves;
}

//Setters
void Map::setPlayerPosition(int row, int col)//Set the player location 
{
    player_position_[0] = row;
    player_position_[1] = col;
}
void Map::setDungeonExit(int row, int col)//Set the exit location 
{
    exit_position_[0] = row;
    exit_position_[1] = col;
}

//Others
/*
displayMap
* Displays the map 
* Depending on the number of moves it will show a hint
*/
void Map::displayMap()
{

    cout << "  N    X is the payer" << endl;
    cout << "W-+-E  0 is unexplored" << endl;
    cout << "  S    The biome letter will show where you have been " << endl;
    //Outputs the map
    for (int x = 0; x < num_rows_; x++)//Loops through the rows
    {
        for (int y = 0; y < num_cols_; y++)//Loops through the columns 
        {
            if (player_position_[0] == x && player_position_[1] == y)//Outputs the player 
            {
                cout << player << " ";
            }
            else if (exit_position_[0] == x && exit_position_[1] == y)//Outputs the exit
            {
                cout << exit << " ";
            }
            else 
            {
                if (Explored[x][y] == true)//If the spot has been explored 
                {
                    cout << charMap[x][y] << " ";  
                }
                else//If the spot has not been explored 
                {
                    cout << unexplored << " "; 
                }
                   
            }
                
        } 
        cout << endl;
    }

    if (numMoves != 0 && numMoves % 3 == 0)//If the number of moves is a multiple of 3
    {
        int i = rand() % 3;
        cout << "---------------------------------------------------------" << endl;
        if (i == 0)//Outputs a random string 
        {
            cout << "| You see smoke from the ";
        }
        else if (i == 1)
        {
            cout << "| You see foot prints going ";
        }
        else
        {
            cout << "| You hear a talking from the ";
        }

        //Output the direction of the exit
        if (exit_position_[0] > player_position_[0])
        {
            cout << "south";
        }
        else if (exit_position_[0] < player_position_[0])
        {
            cout << "north";
        }
        if (exit_position_[1] > player_position_[1])
        {
            cout << "east";
        }
        else if (exit_position_[1] < player_position_[1])
        {
            cout << "west";
        }
        cout << ". It could be people. |" << endl;
        cout << "---------------------------------------------------------" << endl;
    }
}

/*
move
* For each direction input it will change the position of the player
* Records that the spots has been explored 
*/ 
bool Map::move(char direction)
{
    // check input char and move accordingly
    switch (tolower(direction))
    {
    case 'w': // if user inputs w, move up if it is an allowed move
        if (player_position_[0] > 0)
        {
            player_position_[0] -= 1;
            numMoves++;
        }
        else
        {
            return false;
        }
        break;
    case 's': // if user inputs s, move down if it is an allowed move
        if (player_position_[0] < num_rows_ - 1)
        {
            player_position_[0] += 1;
            numMoves++;
        }
        else
        {
            return false;
        }
        break;
    case 'a': // if user inputs a, move left if it is an allowed move
        if (player_position_[1] > 0)
        {
            player_position_[1] -= 1;
            numMoves++;
        }
        else
        {
            return false;
        }
        break;
    case 'd': // if user inputs d, move right if it is an allowed move
        if (player_position_[1] < num_cols_ - 1)
        {
            player_position_[1] += 1;
            numMoves++;
        }
        else
        {
            return false;
        }
        break;
    default:
        return false;   
    }

    Explored[player_position_[0]][player_position_[1]] = true;//Records the explored location 

    return true;
}

//Checks if the player is on the exit
bool Map::isPlayerOnExit()
{
    if (player_position_[0] == exit_position_[0] && player_position_[1] == exit_position_[1])
    {
        return true;//If the player is, return true 
    }
    return false;//If not return false
}