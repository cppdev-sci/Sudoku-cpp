//
#ifndef SUDOKU_H_
#define SUDOKU_H_

#include <vector>
#include <stdlib.h>
#include <string>

class Sudoku {
public:
	//
	//constructors
	//
	Sudoku();
	Sudoku(int); //requires the dimension
	Sudoku(int, int); //requires the dimension and number of hints
	//
	// public member functions
	//
	int getDimension();
	int getHints();
	std::vector<std::vector<int>> getFullBoard();
	std::vector<std::vector<int>> getHintsBoard();
	std::vector<std::vector<int>> getSolvedBoard();
	bool getFullBoardStatus();
	void printFullBoard();
	void printHintsBoard();
	void printSolvedBoard();
	//
private:
	//
	//constants
	//
	static const int MIN_DIMENSION = 4;
	static const int MAX_DIMENSION = 81;
	static const std::vector<int> allowed_dimensions;
	//
	//private member variables
	//
	int dimension;
	int hints;
	bool was_solved;
	std::vector<std::vector<int>> hint_cells;
	std::vector<int> sudoku_numbers;
	std::vector<std::vector<int>> full_board;
	std::vector<std::vector<int>> hints_board;
	std::vector<std::vector<int>> solved_board;
	bool full_board_status; //false: not valid, true: valid, is updated in the [setValidSudoku] method
	//
	//private member functions
	//
	void clearScreen();
	int getRandomNumber(int, int);
	std::vector<int> getRandomNumbers(int, int, int);
	int setDimension(int);
	int setHints(int);
	void setSudokuNumbers();
	void setEmptyBoards();
	void setValidSudoku(std::vector<std::vector<int>>&);
	void ringShift(std::vector<std::vector<int>>&);
	void setHintsCells();
	void setCell(int, int, int, std::vector<std::vector<int>>&);
	void setRow(std::vector<int>, int, std::vector<std::vector<int>>&);
	void setCol(std::vector<int>, int, std::vector<std::vector<int>>&);
	int getCell(int, int, std::vector<std::vector<int>>);
	std::vector<int> getRow(int, std::vector<std::vector<int>>);
	std::vector<int> getCol(int, std::vector<std::vector<int>>);
	std::vector<int> getBox(int, std::vector<std::vector<int>>);
	void swapRows(int, int, std::vector<std::vector<int>>&);
	void swapCols(int, int, std::vector<std::vector<int>>&);
	void shuffleRowsInBand(std::vector<std::vector<int>>&);
	void shuffleColsInStack(std::vector<std::vector<int>>&);
	void shuffleBands(std::vector<std::vector<int>>&);
	void shuffleStacks(std::vector<std::vector<int>>&);
	void swapCellsLabels(std::vector<std::vector<int>>&);
	bool checkSudoku(std::vector<std::vector<int>>);
	bool checkRow(int, std::vector<std::vector<int>>);
	bool checkCol(int, std::vector<std::vector<int>>);
	bool checkBox(int, std::vector<std::vector<int>>);
	void printBoard(const std::vector<std::vector<int>>& board) const;
	std::vector<std::vector<int>> solveSudoku(int, const std::vector<std::vector<int>>&);
	void setSolvedBoard();
	

};

#endif /* SUDOKU_H_ */
