#include "Communication.h"
#include "Game.h"
#include <iostream>
#include <string>
using namespace std;

Communication::Communication(Game* game) : game{game} {}

Communication::~Communication() {}

bool Communication::emptyCheck()
{
    while (cin.peek() == ' ') {cin.ignore();}
    if(cin.peek() == '\n' || cin.peek() == EOF) 
    {
        return true;
    }
    return false;
}

void Communication::communicate()
{   
    string command;
    string position;
    char piece;
    while (cin >> command)
    {
        //find what command it is and do the appropriate game command
        if (!game->isRunning() && command != "game" && command != "setup")
        {//cannot do any other command unless its setup first
            cout << "To start game give players!" << endl;
            cin.ignore(100000000, '\n');
        }
        else
        {
            if (command == "game"){//setup players with game command
                string white, black;
                if (!emptyCheck())
                {
                    cin >> white;
                    if (!emptyCheck())
                    {
                        cin >> black;
                        if (!game->newGame(white, black))
                        {
                            cout << "Invalid game!" << endl;
                            cin.ignore(100000000, '\n');
                        }
                        else
                        {
                            cout << game->printBoard();
                            cout << game->getTurn() << endl;
                            if (game->getState() != "") {cout << game->getState() << endl;}
                        }
                    }
                    else
                    {
                        cout << "Invalid game!" << endl;
                    }
                }
                else
                {
                    cout << "Invalid game!" << endl;
                }
            } else if (command == "setup") {//setup command
                if (!game->isRunning())
                {
                    game->setup();
                    while (cin >> command)
                    {
                        if (command == "+") { //adding in setup
                            if (emptyCheck()) 
                            {
                                cout << "Add was invalid!" << endl;
                            }
                            else
                            {
                                cin >> command;
                                if (command.length() != 1)
                                {
                                    cout << "Invalid piece!" << endl;
                                    cin.ignore(100000000, '\n');
                                }
                                else if (emptyCheck())
                                {
                                    cout << "Add was invalid!" << endl;
                                }
                                else
                                {
                                    piece = command[0];
                                    cin >> position;
                                    if (!game->setupSquare(piece, position))
                                    {
                                        cout << "Add was invalid!" << endl;
                                        cin.ignore(100000000, '\n');
                                    }
                                    else
                                    {
                                        cout << game->printBoard();
                                    }
                                }//end of adding in setup
                            }
                        } else if (command == "-") { // removing in setup
                            if (emptyCheck())
                            {
                                cout << "Remove was invalid!" << endl;
                            }
                            else
                            {
                                cin >> position;
                                if (!game->setupRemoveSquare(position))
                                {
                                    cout << "Remove was invalid!" << endl;
                                    cin.ignore(100000000, '\n');
                                }
                                else
                                {
                                    cout << game->printBoard();
                                }// end removing in setup
                            }
                        } else if (command == "=") {// whos turn in setup
                            if (emptyCheck())
                            {
                                cout << "Invalid colour!" << endl;
                            }
                            else
                            {
                                cin >> command;
                                if (!game->setupTurn(command)) 
                                {
                                    cout << "Invalid colour!" << endl;
                                    cin.ignore(100000000, '\n');
                                }
                            }
                        } else if (command == "done") {// done in setup
                                if (game->done()) {break;}
                                else
                                {
                                    cout << "The board is invalid!" << endl;
                                    cin.ignore(100000000, '\n');
                                }//end done in setup
                        } else {
                            cout << "Invalid setup command!" << endl;
                            cin.ignore(100000000, '\n');
                        }
                    }
                }
                else
                {
                    cout << "Cant setup during a game!" << endl;
                    cin.ignore(100000000, '\n');
                }
            } else if (command == "move") {//move command
                string startPos, endPos, promotion;
                promotion = " ";
                while (cin.peek() == ' ') {cin.ignore();}
                if (cin.peek() == '\n' || cin.peek() == EOF)
                {
                    if(!game->aiMove())
                    {
                        cout << "Invalid move!" << endl;
                        cin.ignore(100000000, '\n');
                    }
                    else
                    {
                        cout << game->printBoard();
                        cout << game->getTurn() << endl;
                        if (game->getState() != "")
                        {
                            cout << game->getState() << endl;//prints checks statelments wins
                        }
                    }
                }
                else
                {
                    cin >> startPos;
                    while (cin.peek() == ' ') {cin.ignore();}
                    if(cin.peek() == '\n' || cin.peek() == EOF) 
                    {
                        cout << "Invalid move!" << endl;
                        cin.ignore(100000000, '\n');
                    }
                    else
                    {
                        cin >> endPos;
                        while (cin.peek() == ' ') {cin.ignore();}
                        if (cin.peek() != '\n' && cin.peek() != EOF)//
                        {
                            cin >> promotion;
                        }
                        if (game->isAiTurn())
                        {
                            cout << "Type 'move' for computer to make its move." << endl;
                            cin.ignore(100000000, '\n');
                        }
                        else if (!game->move(startPos, endPos, promotion))
                        {
                            cout << "Invalid move!" << endl;
                            cin.ignore(100000000, '\n');
                        }
                        else
                        {
                            cout << game->printBoard();
                            cout << game->getTurn() << endl;
                            if (game->getState() != "")
                            {
                                cout << game->getState() << endl;//prints checks statelments wins
                            }
                        }
                    }
                }
            } else if (command == "resign") {//resign command
                string result = game->resign();
                if (result != "") {cout << result << endl;}
            } else{//invalid command
                cout << "Please enter valid command: 'game, setup, move, resign'!" << endl;
                cin.ignore(100000000, '\n');
            }
        }
    }
    cout << endl;
    cout << game->printFinalScore();
}