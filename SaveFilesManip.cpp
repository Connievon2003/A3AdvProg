
#include "SaveFilesManip.h"
#include "Settings.h"
#include "Tile.h"
#include "Board.h"
#include "TileBag.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <cstring>
#include <algorithm>

// All methods that handle access and manipulation of save files
// should go here

// Load the characters in the file into a vector of tiles
void readBoard(std::string values, Board *board)
{

    std::vector<std::string> tilesNLocations;

    // spit out tile+location into vector

    std::string str;

    int n = 0;

    for (long unsigned int i = 0; i < values.length(); i++)
    {

        if (values[i] != ',')
        {
            str += values[i];
        }
        else
        {
            tilesNLocations.push_back(str);
            str = "";
            n++;
        }
    }

    for (int j = 0; j < n; j++)
    {

        std::string tile = tilesNLocations[j];

        Tile *temp = new Tile();

        char colour = tile[0];
        int shape = std::atoi(&tile[1]);
        char y = tile[3];
        int x = std::atoi(&tile[4]);

        temp->setColour(colour);
        temp->setShape(shape);
        board->updateBoard(y, x, temp);
    }
}

// Separates the string in the locations and the tiles
std::vector<std::string> returnVector(std::vector<std::string> vector, std::string value, int i, int *lengthPtr)
{
    char separator = '0';
    int counter = 0;
    if (i == 1)
    {
        separator = ',';
    }
    else if (i == 2)
    {
        separator = '@';
    }
    int k = 0;
    // Temporary string used to split the string.
    std::string str;
    while (value[k] != '\0')
    {
        if (value[k] != separator)
        {
            // Append the char to the temp string.
            str += value[k];
            k++;
        }
        vector.push_back(str);
        ++counter;
        lengthPtr = &counter;
    }
    return vector;
}

// resets the tilebag from the file
void setTileBag(std::string value, TileBag *bag)
{

    for (long unsigned int i = 0; i < value.length(); i += 3)
    {

        Tile *tile = new Tile();
        const char c = value[i];

        tile->setColour(c);
        tile->setShape(std::atoi(&value[i + 1]));

        bag->addTileEnd(tile);
    }
    return;
}

// Saves the game to a text file
void saveGame(std::string saveName, Board *currentState, std::array<Player*, 4> players, int count, TileBag *tilebag, std::string currentPlayer)
{
    //int i = 1;
    std::string path = "./save/";
    path += saveName;
    path += ".txt";

    std::ofstream outfile(path);
    outfile << playerInfo(players[0], 1);
    outfile << playerInfo(players[1], 1);
    if (players[2]->getName() == "none")
    {
        outfile << playerInfo(players[2], 3);
    }
    else
    {
        outfile << playerInfo(players[2], 1);
    }
        if (players[3]->getName() == "none")
    {
        outfile << playerInfo(players[3], 3);
    }
    else
    {
        outfile << playerInfo(players[3], 1);
    }
    outfile << ROWS << ", " << COLUMNS << "\n";
    outfile << currentState->printBoardValues() << "\n";
    outfile << tileBagContents(tilebag) << "\n";
    outfile << std::to_string(count)<< "\n";
    outfile << currentPlayer;
    void close();
}

// retrieves the values of the players to save in file
std::string playerInfo(Player *player, int i)
{   
    std::string str = " ";
    if ( i == 1)
    {
        std::string pName = player->getName();
        std::string pScore = std::to_string(player->getScore());
        std::string pHand = player->getCurrentHands()->printElementChar();
        std::string newLine = "\n";
        str = pName + newLine + pScore + newLine + pHand + newLine;
    }
    else if ( i == 2 ) 
    {
        std::string pName = player->getName();
        std::string pScore = std::to_string(player->getScore());
        std::string newLine = "\n";
        str = newLine + pName + newLine + pScore;
    }
        else if ( i == 3)
    {
        std::string pName = "none";
        std::string pScore = "0";
        std::string pHand = "A1,";
        std::string newLine = "\n";
        str = pName + newLine + pScore + newLine + pHand + newLine;
    }
    return str;
}

std::string boardState(Board *currentState)
{
    std::string strValue = "";
    std::vector<std::vector<Tile *>> vector = currentState->getBoardState();
    for (int col = 0; col < COLUMNS; col++)
    {
        for (int rows = 0; rows < ROWS; rows++)
        {
            std::string str = stringSolution(col, rows, vector);
            std::string empty = "|  ";
            if (str != empty)
            {
                strValue += str + "@" + std::to_string(row[rows]) + std::to_string(COLUMNS) + ",";
            }
        }
        strValue += "\n";
    }
    return strValue;
}

// Assigns a string value to tile vector values to
std::string stringSolution(int col, int row, std::vector<std::vector<Tile *>> vector)
{
    std::string empty = "|  ";
    if (vector[col][row] == nullptr)
    {
        return empty;
    }
    else
    {
        Tile *tile = vector[col][row];
        char str[4] = {};
        str[0] = '|';
        str[1] = tile->getColour();
        str[2] = tile->getShape();
        return str;
    }
}

std::string tileBagContents(TileBag *tilebag)
{
    std::string str = (tilebag->getBagList())->printElementChar();
    return str;
}

std::string getCurrentPlayerName(std::array<Player*, 4> players, std::string currentPlayer)
{
    std::string name1 = players[0]->getName();
    std::string name2 = players[1]->getName();
    std::string name3 = players[2]->getName();
    std::string name4 = players[3]->getName();

    if (currentPlayer == name1)
    {
        return name1;
    }
    else if (currentPlayer == name2)
    {
        return name2;
    }
    else if (currentPlayer == name3)
    {
        return name3;
    }
    else if (currentPlayer == name4)
    {
        return name4;
    }
    else
    {
        return name1;
    }
}

// checks if player is within the 5 top scores and saves the details
bool saveHighScore(std::array<Player*, 5> topScores, Player *player, int count)
{
    bool result = false;

    if (count == 1)
    {
        topScores[count - 1] = player;
        result = true;
    }
    else if (count == 2)
    {
        topScores[count - 1] = player;
        result = true;
    }
    else if (count == 3)
    {
        topScores[count - 1] = player;
        result = true;
    }
    else if (count == 4)
    {
        topScores[count - 1] = player;
        result = true;
    }
    else if (count == 5)
    {
        topScores[count - 1] = player;
        result = true;
    }
    
    topScores = bubbleSort(5, topScores);
    if (count > 5 && topScores[0]->getScore() < player->getScore())
    {
        topScores[0] = player;
        topScores = bubbleSort(5, topScores);
        result = true;
    }
    saveScores(topScores, count, result);
    printTopScores(topScores);
    return result;
}

// Sorts the array of top Scores
std::array<Player*, 5> bubbleSort(int count, std::array<Player*, 5> topScores)
{
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = i; j < count; j++)
        {
            if (topScores[i]->getScore() > topScores[j]->getScore())
            {
                Player* temp = topScores[i];
                topScores[i] = topScores[j];
                topScores[j] = temp;
            }
        }
    }

    return topScores;
}

// Saves the top scores in a file
void saveScores(std::array<Player*, 5> topScores, int count, bool success)
{
    if (success)
    {
        std::ofstream outfile;
        outfile.open("saveScores.txt");
        outfile << count;
        for (int i = 0; i < 5; i++)
        {
            outfile << playerInfo(topScores[i], 2);
        }
        void close();
    }
}

// Prints the Top 5 Scores
void printTopScores(std::array<Player*, 5> topScores) 
{
    std::cout << "\n>THE TOP 5 PLAYER ARE \n";
        for (int i = 0; i < 5; i++)
    {
        std::cout << "Name: " << topScores[i]->getName() << " Score: " << topScores[i]->getScore() <<std::endl;
    }
}

// Loads the Top Scores from the file
int loadScores(std::array<Player*, 5> topScores)
{
    int count = 0;
    std::ifstream file("saveScores.txt");
    if (file.is_open()){
        int i = 0;
        int j = 0;
        std::string line;
        while (!file.eof())
        {
            std::getline(file, line);
            if (i == 0)
            {
                count = stoi(line);
            }
            else if ( i % 2 == 1)
            {
                topScores[j]->setName(line); 
            }
            else
            {
                topScores[j]->setScore(stoi(line), 2);
                j++;
            }
            i++;
        }
    }
    return count;
}
