//

#include "sudokuPlay.h"
#include "printASCII.h"
#include <iostream>
#include <iomanip>
#include <cmath>
#include <vector>
#include <unistd.h>
#include <random>
#include <bits/stdc++.h>
#include <stdlib.h>
//
//Constructors
//
sudokuPlay::sudokuPlay()
{
	Sudoku playerSudoku;
	valid_sudoku_status = playerSudoku.getFullBoardStatus();
	dimension = playerSudoku.getDimension();
	hints = playerSudoku.getHints();
	hints_board = playerSudoku.getHintsBoard();
	player_board = playerSudoku.getHintsBoard();
	solved_board = playerSudoku.getFullBoard();
	player_solved = false;
}
//
sudokuPlay::sudokuPlay(int dim)
{
	Sudoku playerSudoku(dim);
	valid_sudoku_status = playerSudoku.getFullBoardStatus();
	dimension = playerSudoku.getDimension();
	hints = playerSudoku.getHints();
	hints_board = playerSudoku.getHintsBoard();
	player_board = playerSudoku.getHintsBoard();
	solved_board = playerSudoku.getFullBoard();
	player_solved = false;
}
//
sudokuPlay::sudokuPlay(int dim, int h)
{
	Sudoku playerSudoku(dim, h);
	valid_sudoku_status = playerSudoku.getFullBoardStatus();
	dimension = playerSudoku.getDimension();
	hints = playerSudoku.getHints();
	hints_board = playerSudoku.getHintsBoard();
	player_board = playerSudoku.getHintsBoard();
	solved_board = playerSudoku.getFullBoard();
	player_solved = false;
}
//
//
bool sudokuPlay::getValidSudokuStatus() {return valid_sudoku_status;}
//
//helper function
//returns a random integer between the arguments [min-max]
//	
int sudokuPlay::getRandomNumber(int min, int max)
{// Validate inputs
	if (min > max) std::swap(min, max); // Ensure min <= max
	//Seed the random generator with random_device
	std::random_device rd;
	std::mt19937 gen(rd()); // Mersenne Twister engine
	std::uniform_int_distribution<> distrib(min, max); // Uniform distribution
	return distrib(gen);
}
//
//
//
//
//
//helper function
//returns [count] different random numbers in the range [min], [max]
//
std::vector<int> sudokuPlay::getRandomNumbers(int count, int min, int max)
{
	std::vector<int> numbers;
	int candidate{};

	// Validate inputs
	if (count <= 0) return numbers;
	if (min > max) std::swap(min, max); // Ensure min <= max

	//Seed the random generator with random_device
	std::random_device rd;
	std::mt19937 gen(rd()); // Mersenne Twister engine
	std::uniform_int_distribution<> distrib(min, max); // Uniform distribution
	// Generate the numbers

	for (int i = 0; i < count; ++i)
	{
		candidate = distrib(gen);
			
		//check to ensure non repeating values
		while (std::count(numbers.begin(), numbers.end(), candidate) > 0)
		{
			candidate = distrib(gen);
		}
			
		numbers.push_back(candidate);
	}

	return numbers;
}
//
//
//
// public printing functions
//
void sudokuPlay::printGreeting()
{
	printASCII ascii_printer;
	ascii_printer.text("SUDOKU", "boomer");
}
//
void sudokuPlay::printGameOver()
{
	printASCII ascii_printer;
	ascii_printer.text(">>> GAME OVER <<<", "small");
}
//
void sudokuPlay::printYouWin()
{
	clearScreen();
	printGreeting();
	printSolvedBoard();
	printASCII ascii_printer;
	ascii_printer.text("YOU WIN!", "small");
}
//
//
//
// self explanatory
void sudokuPlay::clearScreen() { std::cout << "\033[2J\033[1;1H"; }
//
//
//
//
//
void sudokuPlay::printBoard(const std::vector<std::vector<int>>& board) const
{
    // Side length of each box (e.g. 3 for a 9x9 board)
    const int boxSize = static_cast<int>(std::lround(std::sqrt(dimension)));
    
    // Number of digits in the largest value
    const int width = static_cast<int>(std::to_string(dimension).size());
    
    // Horizontal separator, e.g. +-------+-------+
    std::string separator = "+";
    for (int box = 0; box < boxSize; ++box) {
        separator += std::string(boxSize * (width + 2) + 1, '-') + "+";
    }
    
    for (int row = 0; row < dimension; ++row) {
        if (row % boxSize == 0) {
            std::cout << separator << '\n';
        }
        
        for (int col = 0; col < dimension; ++col) {
            if (col % boxSize == 0) {
                std::cout << "| ";
            }
            
            if (board[row][col] == 0) {
                std::cout << std::string(width, ' ');      // empty cell
            } else {
                std::cout << std::setw(width) << board[row][col];
            }
            
            std::cout << "  ";
        }
        std::cout << "|\n";
    }
    std::cout << separator << '\n';
}
//
void sudokuPlay::printHintsBoard() { printBoard(hints_board); }
//
void sudokuPlay::printPlayerBoard() { printBoard(player_board); }
//
void sudokuPlay::printSolvedBoard() { printBoard(solved_board); }
//
//
//
void sudokuPlay::printRandomBoard()
{
	std::vector<std::vector<int>> random_board;
	std::vector<int> random_row;
	int default_value = 0;
	random_board.resize(dimension, std::vector<int>(dimension, default_value));
	
	for (auto i = 0; i < dimension; ++i)
	{
		random_row = getRandomNumbers(dimension, 1, dimension);
		
		for (auto j = 0; j < dimension; ++j)
		{
			if (player_board[i][j] == 0)
			{
				setCell(i, j, random_row[j], random_board);
			}
			else
			{
				setCell(i, j, player_board[i][j], random_board);
			}
		}
		
		random_row.clear();
	}
	
	printBoard(random_board);
	std::cout << "\r" << std::flush;
	std::cout << std::flush;
}
//
//
//
void sudokuPlay::hasPlayerSolved()
{
	if (player_board == solved_board) player_solved = true;
}
//
bool sudokuPlay::getPlayerSolvedStatus()
{
	return player_solved;
}
//
void sudokuPlay::updatePlayerBoard(int row, int col, int val, std::string bad_val, std::string is_hint)
{	
	if (player_board[row-1][col-1] == 0)
	{
		if (solved_board[row-1][col-1] == val)
		{
			setCell(row-1, col-1, val, player_board);	
		}
		else
		{
			std::cout << bad_val <<  " --> [" << row << "][" << col << "] = " << val << std::endl;
			sleep(2);
			std::cout << std::flush;
		}
	}
	else
	{
		std::cout << is_hint << std::endl;
		sleep(2);
		std::cout << std::flush;
	}
	
	hasPlayerSolved();
}
//
//
//sets the value of a cell of the board
//
void sudokuPlay::setCell(int row, int col, int val, std::vector<std::vector<int>>& board)
{
	board[row][col] = val;
}
//
int sudokuPlay::getDimension() {return dimension;}
//
//
//

