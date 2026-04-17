#ifndef MAP_H
#define MAP_H

#include <iostream>

using namespace std;

class Map
{
private:

    //Player
    const char unexplored = '0';
    const char player = 'X';
    const char exit = '0';//Changes the exit char
    
    //Positions
    int player_position_[2];//player position (row,col)
    int exit_position_[2];//exit position (row,col)

    static const int num_rows_ = 12;//number of rows in map
    static const int num_cols_ = 12;//number of columns in map

    char charMap[12][12];//Holds the biomes in each part of the map
    bool Explored[12][12];//Holds the map of where the player has been

    int numMoves = 0;

public:
    Map();//Defalt constructor

    void resetMap();//Generates the map, player location, and exit location

    //Getters
    int getPlayerRow();//Returns player row
    int getPlayerCol();//Returns player column
    int getExitRow();//Return exit row
    int getExitCol();//Return exit column
    char getPlayerBiome();//Return player biome
    int getNumMoves();//Return number of moves

    //Setters
    void setPlayerPosition(int row, int col);//Set the player location 
    void setDungeonExit(int row, int col);//Set the exit location 
    

    //Others
    void displayMap();//Outputs the map 
    bool move(char direction);//Moves the player
    bool isPlayerOnExit();//Checks if the player is on the exit 



};
#endif