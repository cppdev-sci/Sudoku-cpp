//
#ifndef SUDOKUPLAY_H_
#define SUDOKUPLAY_H_

#include <vector>
#include <chrono>
#include "printASCII.h"
#include "Sudoku.h"

class sudokuPlay {
public:
	sudokuPlay();
	sudokuPlay(int);
	sudokuPlay(int, int);
	int getDimension();
	void printGreeting();
	void printGameOver();
	void printYouWin();
	void clearScreen();
	void printHintsBoard();
	void printPlayerBoard();
	void printSolvedBoard();
	void printRandomBoard();
	void updatePlayerBoard(int, int, int, std::string, std::string);
	bool getPlayerSolvedStatus();
	bool getValidSudokuStatus();

	
private:
	int dimension;
	int hints;
	bool player_solved;
	bool valid_sudoku_status;
	Sudoku playerSudoku;
	int getRandomNumber(int, int);
	std::vector<int> getRandomNumbers(int, int, int);
	std::vector<std::vector<int>> hints_board;
	std::vector<std::vector<int>> player_board;
	std::vector<std::vector<int>> solved_board;
	void printBoard(const std::vector<std::vector<int>>& board) const;
	void setCell(int, int, int, std::vector<std::vector<int>>&);
	void hasPlayerSolved();
};

#endif /* SUDOKUPLAY_H_ */
