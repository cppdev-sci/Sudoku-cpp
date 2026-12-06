//
#include <iostream>
#include <iomanip>
#include <ios>
#include <string>
#include <bits/stdc++.h>
#include <stdlib.h>
#include <unistd.h>
#include <chrono>
#include <thread>
#include "sudokuPlay.h"
#include "printASCII.h"

using namespace std::chrono_literals;

//
// self explanatory
void clearScreen() { std::cout << "\033[2J\033[1;1H"; }
//
//
//
// Prints the elapsed time in a readable format
//
void printElapsed(std::chrono::steady_clock::duration elapsed) {
    using namespace std::chrono;

    auto remaining = duration_cast<milliseconds>(elapsed);

    // Extract each unit and subtract it from what's left
    const auto h = duration_cast<hours>(remaining);
    remaining -= h;
    const auto m = duration_cast<minutes>(remaining);
    remaining -= m;
    const auto s = duration_cast<seconds>(remaining);
    remaining -= s;
    const auto ms = remaining;

    const char oldFill = std::cout.fill('0');

    std::cout << "Elapsed time: "
              << std::setw(2) << h.count() << ':'
              << std::setw(2) << m.count() << ':'
              << std::setw(2) << s.count() << '.'
              << std::setw(3) << ms.count() << '\n';

    std::cout.fill(oldFill);  // restore the stream's fill character
}
//
//
// Checks the input
int readInput_Int(std::string message)
{
	int input {};
	bool valid = false;
	
	do
	{
		std::cout << message << std::flush;
		std::cin >> input;
		
		if (std::cin.good())
		{
			valid = true;
		}
		else
		{
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
			std::cout << "Invalid input. " << message << std::endl;
			std::cout << std::flush;
		}
	} while (!valid);
	
	return input;
}
//
//
// Overloads previous function, 0 arguments
int readInput_Int()
{
	int input {};
	bool valid = false;
	
	do
	{
		//std::cout << message << std::flush;
		std::cin >> input;
		
		if (std::cin.good())
		{
			valid = true;
		}
		else
		{
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
			std::cout << "Invalid input. Try again" << std::endl;
		}
	} while (!valid);
	
	return input;
}
//
//
//
// Main program
int main(int argc, char * argv[]) {
	
	//Starting time
	const auto start = std::chrono::steady_clock::now();
	 
	int size, row, col, val, ans;
	std::vector<int> allowed_dimensions = {4, 9, 16, 25, 36, 49, 64, 81};
	//
	//Messages
	//
	std::string ask_size = ">>> Enter the size of the Sudoku you want to play (4, 9, 16, 25, 36, 49, 64 or 81): ";
	//
	//asks for size of the Sudoku board
	//
	clearScreen();
	printASCII ascii_printer;
	ascii_printer.text("SUDOKU", "boomer");
	ans = readInput_Int(ask_size);
	
	while (std::find(allowed_dimensions.begin(), allowed_dimensions.end(), ans) == allowed_dimensions.end())
	{
		ans = readInput_Int(ask_size);
	}
	
	size = ans;
	
	clearScreen();
	sudokuPlay mySudoku(size);
	mySudoku.printGreeting();
	mySudoku.printHintsBoard();
	//
	//more messages
	//
	std::string ask_val = ">>> Enter the number you want to set (1-";
	ask_val.append(std::to_string(mySudoku.getDimension()));
	ask_val.append(", or 0 for exit): ");
	std::string ask_row = ">>> Enter the row number (1-";
	ask_row.append(std::to_string(mySudoku.getDimension()));
	ask_row.append(", or 0 for exit): ");
	std::string ask_col = ">>> Enter the column number (1-";
	ask_col.append(std::to_string(mySudoku.getDimension()));
	ask_col.append(", or 0 for exit): ");
	std::string bad_val = ">>> Incorrect.";
	std::string is_hint_val = ">>> Can't change a not empty cell.";
	//
	//
	//
	// Main game loop
	//
	//
	if (mySudoku.getValidSudokuStatus()) //checks if a valid Sudoku was generated
	{
		while ( !mySudoku.getPlayerSolvedStatus()) //checks if the player has completed the Sudoku
		{	
			auto deadline = std::chrono::steady_clock::now() + 500ms;
		
			//shows a transition effect
			while (std::chrono::steady_clock::now() < deadline)
			{
				clearScreen();
				mySudoku.printGreeting();
				mySudoku.printRandomBoard();
				std::cout << std::flush;
				std::this_thread::sleep_for(std::chrono::milliseconds(100));
				clearScreen();
			}
		
			mySudoku.printGreeting();
			mySudoku.printPlayerBoard();
			std::cout << std::flush;
		//
		//asks the player to input the row of the cell to be changed 
		//
			ans = readInput_Int(ask_row);
		
			while (ans < 0 || ans > mySudoku.getDimension())
				{
					ans = readInput_Int(ask_row);
				}
		// exits the main game loop
			if (ans == 0) {break;}
		//
			row = ans;
		//
		//
		//
		//
		//
		//asks the player to input the column of the cell to be changed
		//
			ans = readInput_Int(ask_col);

			while (ans < 0 || ans > mySudoku.getDimension())
			{
				ans = readInput_Int(ask_col);
			}
		// exits the main game loop
			if (ans == 0) {break;}
		//
		//
			col = ans;
		//
		//
		//
		//asks for the value to set in the [row][col] cell
		//
			ans = readInput_Int(ask_val);

			while (ans < 0 || ans > mySudoku.getDimension())
			{
				ans = readInput_Int(ask_val);
			}
		// exits the main game loop
			if (ans == 0) {break;}
		//
			val = ans;
		//
		//
		//updates the board with the player input
			mySudoku.updatePlayerBoard(row, col, val, bad_val, is_hint_val);
		} //end of main while loop
		
		//
		if (mySudoku.getPlayerSolvedStatus())
		{
			mySudoku.printYouWin();
		}
		else
		{
			mySudoku.printGameOver();
		}
		
		
	} //end of main if block
	else
	{
		std::cout << "Couldn't generate a valid Sudoku. Check The code." << std::endl;
	}
	//
	//
	// End time
	const auto end = std::chrono::steady_clock::now();
	//Total gameplay time
	printElapsed(end - start);
	return 0;
}

