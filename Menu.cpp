#include <iostream>
#include <fstream>
#include <cstring>
#include <string>
#include <algorithm>
#include "Menu.h"

#define EXIT_SUCCESS 0

// The Menu Class is all functionality that can be accessed when first
// opening qwirkle. Originally was a series of methods in a file
// but we found it to be more readable to create a class out of it. 

Menu::Menu() {}
Menu::~Menu() {}

void Menu::mainMenu()
{
    /* Displays main menu content */
    menuContent = "Menu\n"
                  "-----\n"
                  "1. New Game\n"
                  "2. Load Game\n"
                  "3. Credits\n"
                  "4. Quit\n";
    std::cout << menuContent;
    std::cout << "\n>";
}

void Menu::creditDisplay()
{
    // system("clear");
    std::cout << std::endl
              << "- - - - - - - -" << std::endl;
    std::cout << "Created by: " << std::endl;
    std::cout << "Name: Connor Logan" << std::endl;
    std::cout << "Student ID: s3768929" << std::endl;
    std::cout << "Email: connor.j.logan@outlook.com" << std::endl
              << std::endl;

    std::cout << "Name: Constanza Von Marees" << std::endl;
    std::cout << "Student ID: s3777909" << std::endl;
    std::cout << "Email: s3777909@student.rmit.edu.au" << std::endl
              << std::endl;

    std::cout << "Name: Peter Choi" << std::endl;
    std::cout << "Student ID: s3756382" << std::endl;
    std::cout << "Email: s3756382@student.rmit.edu.au" << std::endl
              << std::endl;

    std::cout << "Name: Stacey Voyka" << std::endl;
    std::cout << "Student ID: s3637177" << std::endl;
    std::cout << "Email: s3637177@student.rmit.edu.au" << std::endl;
    std::cout << "- - - - - - - -" << std::endl
              << std::endl;
}

// Creates new users out of user input. Tiles are dealt out the player classes here
// and the tilebag and board are initialised

int Menu::newGameMenu(std::array<Player*, 4> players, TileBag *bag, Board *board)
{
    
    // Enter Player 1's name
    bool playerNameLoop = true;

    std::cout << "\nStarting a New Game\n\n";

    int numberPlayers = 2;
    bool correctInput = false;
    while (correctInput == false)
    {
        std::cout << "How many players for this game?(Min2 Max4)\n";
        std::string input;
        std::cin >> input;
        if (numCheck(input) != 0)
        {
            if (std::stoi(input) < 5 && std::stoi(input) > 1)
            {
                numberPlayers = std::stoi(input);
                correctInput = true;
                std::cin.clear();
            }
            else 
            {
                std::cout << "Please enter only numbers between 2 and 4 \n";
            }  
        }
        else 
        {
            std::cout << "Please enter only numbers between 2 and 4, no letters \n";
        }
    }

    int i = 0;
    // Loops until name requirements are met
    while (playerNameLoop == true)
    {
        std::cout << "Enter a name for player " << i + 1 << " (uppercase characters only)\n>  ";
        if (!std::cin.eof())
        {

            std::string name;
            std::cin >> name;

            if (nameCheck(name) == true)
            {
                players[i]->setName(name);
                players[i]->dealTiles(bag->getBagList(), numberPlayers);
                std::cout << "Player " << i + 1 << " Created\n";
                i++;
                if ( i == numberPlayers)
                {
                    playerNameLoop = false;
                }
                std::cin.clear();
                std::cin.ignore();
                
            }
            else if ( name == "quit")
            {
                std::cout << "Goodbye\n";
                playerNameLoop = false;
                exit(EXIT_SUCCESS);
            }
            else
            {
                std::cout << "\n(Names must not have "
                          << "numbers and symbols. "
                          << "Name must also be in upper case characters.)\n";
            }
            
        }
        else
        {
            std::cout << "Goodbye\n";
            playerNameLoop = false;
            exit(EXIT_SUCCESS);
        }
    }

    //playerNameLoop = true;

    // Enter Player 2's name
    // Loops until name requirements are met
    // while (playerNameLoop == true)
    // {
    //     std::cout << "Enter a name for player 2 (uppercase characters only)\n>  ";
    //     if (!std::cin.eof())
    //     {

    //         std::string name2;
    //         std::cin >> name2;

    //         if (nameCheck(name2) == true)
    //         {

    //             player2->setName(name2);
    //             player2->dealTiles(bag->getBagList());
    //             playerNameLoop = false;
    //             std::cout << "Player 2 Created\n";

    //             std::cin.clear();
    //             std::cin.ignore();
    //         }
    //         else
    //         {
    //             std::cout << "\n(Names must not have "
    //                       << "numbers and symbols. "
    //                       << "Name must also be in upper case characters.)\n";
    //         }
    //     }
    //     else
    //     {
    //         std::cout << "Goodbye\n";
    //         playerNameLoop = false;
    //         exit(EXIT_SUCCESS);
    //     }
    // }
    return numberPlayers;
}

// Open up the filestream, access the save file from user input only if its correct
// load all information into objects ready to be passed into the gameloop.

bool Menu::loadGameMenu(std::array<Player*, 4> players, TileBag *bag, Board *board, int *numberPlayersPtr)
{
    // system("clear");
    // Take user input for filename

    std::string input = "";

    std::cout << "What is the name of your save file: (Enter without file extension)";
    std::cout << "\n>";
    std::getline(std::cin >> std::ws, input);
    // std::cin >> input;

    std::ifstream ifile;
    std::string savedFile = "./save/";
    savedFile += input;
    savedFile += ".txt";

    ifile.open(savedFile);

    if (!ifile)
    {
        return false;
    }
    std::string line;

    int i = 0;
    int numP = 0;
    while (getline(ifile, line))
    {
        if (i == 0)
        {
            numP = std::stoi(line);
            *numberPlayersPtr = numP;
        }
        else if (i == 1)
        {
            players[0]->setName(line);
        }
        else if (i == 2)
        {
            std::string score = line;
            players[0]->setScore(stoi(score), 2);
        }
        else if (i == 3)
        {
            players[0]->setCurrentHand(line, players[0], numP);
        }
        else if (i == 4)
        {
            players[1]->setName(line);
        }
        else if (i == 5)
        {
            std::string score = line;
            players[1]->setScore(stoi(score), 2);
        }
        else if (i == 6)
        {
            players[1]->setCurrentHand(line, players[1], numP);
        }
        else if (i == 7)
        {
            players[2]->setName(line);
        }
        else if (i == 8)
        {
            std::string score = line;
            players[2]->setScore(stoi(score), 2);
        }
        else if (i == 9)
        {
            players[2]->setCurrentHand(line, players[2], numP);
        }
        else if (i == 10)
        {
            players[3]->setName(line);
        }
        else if (i == 11)
        {
            std::string score = line;
            players[3]->setScore(stoi(score), 2);
        }
        else if (i == 12)
        {
            players[3]->setCurrentHand(line, players[3], numP);
        }
        else if (i == 13)
        {
            // Empty board is already initialised
        }
        else if (i == 14)
        {
            readBoard(line, board);
        }
        else if (i == 15)
        {
            setTileBag(line, bag);
        }
        else if (i == 16)
        {
            if (line == players[0]->getName())
            {
            }
            else if (line == players[1]->getName())
            {
                Player* temp = players[0];
                players[0] =  players[1];
                players[1] = players[2];
                players[2] = players[3];
                players[3] = temp;
            }
            else if (line == players[2]->getName())
            {
                Player* temp0 = players[0];
                Player* temp1 = players[1];
                players[0] =  players[2];
                players[1] = players[3];
                players[2] = temp0;
                players[3] = temp1;
            }
            else if (line == players[3]->getName())
            {
                Player* temp = players[0];
                players[0] =  players[3];
                players[3] = players[2];
                players[2] = players[1];
                players[1] = temp;
            }
            // int j = 0;
            // while (j < 4)
            // {
            //     if (line == players[0]->getName())
            //     {
            //         j = 0;
            //     }
            //     else
            //     {
            //         // swap player pointers to next player
            //         // so they go first
            //         players = rotatePointers(players);
            //     }
            //     j--;
            // }
        }
        i++;
    }

    ifile.close();

    return true;
}

// Checks if name is valid
bool Menu::nameCheck(std::string name)
{
    bool uppConfirm;
    if (std::all_of(name.begin(), name.end(), [](char e)
                    { return std::isupper(e); }))
    {
        return uppConfirm = true;
    }
    else
    {
        return uppConfirm = false;
    }
}

int Menu::numCheck(std::string& input)
{
    return std::count_if(input.begin(), input.end(), [](unsigned char c){ return std::isdigit(c);}); 
}

// std::array<Player*, 4> Menu::rotatePointers(std::array<Player*, 4> players)
// {
//     Player *temp;
//     temp = players[0];
//     for (int k = 1; k < 4; k++)
//     {
//         players[k - 1]= players[k];
//     }
//     players[3] = temp;
//     return players;
// }
