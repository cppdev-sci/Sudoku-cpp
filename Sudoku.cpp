//
#include "Sudoku.h"
#include <iostream>
#include <iomanip>
#include <vector>
#include <random>
#include <cmath>
#include <string>
#include <bits/stdc++.h>
#include <stdlib.h>
#include <unistd.h>
//
//
//
//Default constructor with no parameters
// It builds a valid 9x9 Sudoku with 17 hints
// 
//
Sudoku::Sudoku() {
	dimension = 9;
	hints = getRandomNumber(17, 20);
	setSudokuNumbers();
	setEmptyBoards();
	setValidSudoku(full_board);
	setHintsCells();
	
}
//
//
//
// Constructor with 1 parameter
// It builds a valid Sudoku with a ramndom ammount of hints based on theory
//
Sudoku::Sudoku(int dim)
{
	dimension = setDimension(dim);
	hints = setHints(0);
	setSudokuNumbers();
	setEmptyBoards();
	setValidSudoku(full_board);
	setHintsCells();
}
//
//
//
// Constructor with 2 parameters
// It builds a valid Sudoku and check if the hints are within the range [1,dimension]
//
Sudoku::Sudoku(int dim, int h)
{
	dimension = setDimension(dim);
	hints = setHints(h);
	setSudokuNumbers();
	setEmptyBoards();
	setValidSudoku(full_board);
	setHintsCells();
}
//
//
//
//
//
// private members
//
//member initialization
//
const std::vector<int> Sudoku::allowed_dimensions ({4, 9, 16, 25, 36, 49, 64, 81});
//
//
//
//
// private member functions
//
//self explanatory function name...
//
void Sudoku::clearScreen() { std::cout << "\033[2J\033[1;1H"; }
//
//
//
//
//
//helper function
//returns a random integer between the arguments [min-max]
//	
int Sudoku::getRandomNumber(int min, int max)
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
std::vector<int> Sudoku::getRandomNumbers(int count, int min, int max)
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
//
//
// ensures right value for the [dimension] member variable
//
int Sudoku::setDimension(int dim)
{
	int val_dim = 9;
	
	if (dim <= 4) {val_dim =  4;}
	else if (dim > 4 && dim <= 9) {val_dim =  9;}
	else if (dim > 9 && dim <= 16) {val_dim =  16;}
	else if (dim > 16 && dim <= 25) {val_dim =  25;}
	else if (dim > 25 && dim <= 36) {val_dim =  36;}
	else if (dim > 36 && dim <= 49) {val_dim =  49;}
	else if (dim > 49 && dim <= 64) {val_dim =  64;}
	else if (dim > 64) {val_dim =  81;}
	
	return val_dim;
}
//
int Sudoku::setHints(int h)
{
	int val_hints = h;
	
	switch(dimension)
	{
		case 4:
			if (h < 1 || h > 16) {val_hints =  4;}
			break;
		case 9:
			if (h < 1 || h > 81) {val_hints = getRandomNumber(17, 20);}
			break;
		case 16:
			if (h < 1 || h > 256) {val_hints = getRandomNumber(15, 64);}
			break;
		case 25:
			if (h < 1 || h > 625) {val_hints = getRandomNumber(24, 156);}
			break;
		case 36:
			if (h < 1 || h > 1296) {val_hints = getRandomNumber(35, 324);}
			break;
		case 49:
			if (h < 1 || h > 2401) {val_hints = getRandomNumber(48, 600);}
			break;
		case 64:
			if (h < 1 || h > 4096) {val_hints = getRandomNumber(63, 1024);}
			break;
		case 81:
			if (h < 1 || h > 6561) {val_hints = getRandomNumber(80, 1640);}
			break;
	}

	return val_hints;
}
//
//
//
//
//fills the member variable [sudoku_numbers] with the numbers allowed in the board 	
void Sudoku::setSudokuNumbers()
{
	for (int i = 1; i < dimension + 1; ++i)
	{
		sudoku_numbers.push_back(i);
	}
}
//
//
//
//
//sets the initial Sudoku boards with zeroes
//
void Sudoku::setEmptyBoards()
{
	int default_value = 0;
	full_board.resize(dimension, std::vector<int>(dimension, default_value));
	hints_board.resize(dimension, std::vector<int>(dimension, default_value));
	solved_board.resize(dimension, std::vector<int>(dimension, default_value));
}
//
//
//
// Starts with the ring shift Method
// and from there applies several randomization functions
// ensuring that a valid and randomized Sudoku is being generated
//
void Sudoku::setValidSudoku(std::vector<std::vector<int>>& board)
{
	//sets an initial valid sudoku
	ringShift(board);
	
	//symmetry operations
	shuffleRowsInBand(board);
	shuffleColsInStack(board);
	shuffleBands(board);
	shuffleStacks(board);
	swapCellsLabels(board);
	
	//sets the member variable "full_board_status"
	// that tells if the generated Sudoku is valid
	//
	if (checkSudoku(board))
	{
		full_board_status = true;
	}
	else
	{
		std::cout << ">>> [ WARNING ] A valid Sudoku could not be generated " << std::endl;
		full_board_status = false;
	}
}
//
//
// returns the variable "full_board_status"
// that tells if the generated Sudoku is valid
//
 bool Sudoku::getFullBoardStatus()
 {
	return full_board_status;
 }
//
//
// Fills a starting valid Sudoku with the "Ring Shift" Method 
//
void Sudoku::ringShift(std::vector<std::vector<int>>& board)
{
	int val;
	int N = dimension;
	int B = sqrtl(dimension);
	
	for (int r = 0; r < dimension; ++r)
	{
		for (int c = 0; c < dimension; ++c)
		{
			val = ( B * (r % B)  +  (r / B)  +  c ) % N  + 1;
			setCell(val, r, c, board);
		}
	}
}
//
//
//
//
//
//sets the hints in the hints_board and the player_board
//
void Sudoku::setHintsCells()

{
	//selection of random cells to show hints
	//
	std::vector<int> cells = getRandomNumbers(hints, 0, (dimension * dimension) - 1);
	std::vector<int> coord;
	int val, row, col;
	
	//fills the hint_cells vector member variable with the cells coordinates to show them as hints
	for (int i = 0; i < hints; ++i)
	{
		//calculates the coordinates (row, col) of each cell
	    row = cells[i] / dimension;
	    col = cells[i] % dimension;
		coord.push_back(row);
		coord.push_back(col);
		hint_cells.push_back(coord); //member variable
		coord.clear();
	}
	
	//sets the hints in the board to show
	for (long unsigned int i = 0; i < hint_cells.size(); ++i)
	{
		row = hint_cells[i][0];
		col = hint_cells[i][1];
		val = getCell(row, col, full_board);
		setCell(val, row, col, hints_board);
	}
}
//
//
//
//
//
//
//sets the value of a cell of the board
//
void Sudoku::setCell(int val, int row, int col, std::vector<std::vector<int>>& board)
{
	board[row][col] = val;
}
//
//
//
//
// Randomnly shuffle the rows in a band (a 9x9 Sudoku has 3 bands of 3 rows)
//
void Sudoku::shuffleRowsInBand(std::vector<std::vector<int>>& board)
{
	int bands = sqrtl(dimension);
	int step = bands;
	int target_band = getRandomNumber(0, bands-1);
	int start_row = target_band * step;
	int end_row = start_row + (step - 1);
	std::vector<int> target_rows = getRandomNumbers(2, start_row, end_row);
	swapRows(target_rows[0], target_rows[1], board);
}
//
//
//
//
// Randomnly shuffle the columns in a stack (a 9x9 Sudoku has 3 stacks of 3 columns)
//
void Sudoku::shuffleColsInStack(std::vector<std::vector<int>>& board)
{
	int stacks = sqrtl(dimension);
	int step = stacks;
	int target_stack = getRandomNumber(0, stacks-1);
	int start_col = target_stack * step;
	int end_col = start_col + (step - 1);
	std::vector<int> target_cols = getRandomNumbers(2, start_col, end_col);
	swapCols(target_cols[0], target_cols[1], board);
}
//
//
//
// Randomly shuffle  the bands of the Sudoku
//
void Sudoku::shuffleBands(std::vector<std::vector<int>>& board)
{
	int bands = sqrtl(dimension);
	int step = bands;
	int rows_in_band = bands;
	std::vector<int> target_bands = getRandomNumbers(2, 0, bands-1);
	int start_row_1 = step*target_bands[0];
	int start_row_2 = step*target_bands[1];
	
	for (int i = 0; i < rows_in_band; ++i)
	{
		swapRows(start_row_1 + i, start_row_2 + i, board);
		
	}
}
//
//
// Randomly shuffle the stacks of the Sudoku
//
void Sudoku::shuffleStacks(std::vector<std::vector<int>>& board)
{
	int stacks = sqrtl(dimension);
	int step = stacks;
	int cols_in_stack = stacks;
	std::vector<int> target_stacks = getRandomNumbers(2, 0, stacks-1);
	int start_col_1 = step*target_stacks[0];
	int start_col_2 = step*target_stacks[1];
	
	for (int i = 0; i < cols_in_stack; ++i)
	{
		swapCols(start_col_1 + i, start_col_2 + i, board);
		
	}
}
//
//
//
// Swaps the positions of 2 rows
//
void Sudoku::swapRows(int r1, int r2, std::vector<std::vector<int>>& board)
{
	std::vector<int> row1 = getRow(r1, board);
	std::vector<int> row2 = getRow(r2, board);
	setRow(row1, r2, board);
	setRow(row2, r1, board);
}
//
//
// Swaps the positions of 2 columns
//
void Sudoku::swapCols(int c1, int c2, std::vector<std::vector<int>>& board)
{
	std::vector<int> col1 = getCol(c1, board);
	std::vector<int> col2 = getCol(c2, board);
	setCol(col1, c2, board);
	setCol(col2, c1, board);
}
//
//
//
void Sudoku::swapCellsLabels(std::vector<std::vector<int>>& board)
{
	int count = 2 * (dimension / 2);
	std::vector<int> relabel_targets = getRandomNumbers(count, 1, dimension);
	std::vector<int> targets;
	std::vector<int> new_labels;
	
	for (int i = 0; i < (count / 2); ++i)
	{
		targets.push_back(relabel_targets[i]);
		new_labels.push_back(relabel_targets[i+(count / 2)]);
	}
	
	for (long unsigned int i = 0; i < targets.size(); ++i)
	{
		for (int j = 0; j < dimension; ++j)
		{
			for (int k = 0; k < dimension; ++k)
			{
				if (board[j][k] == targets[i])
				{
					setCell(new_labels[i], j, k, board);
				}
				else if (board[j][k] == new_labels[i])
				{
					setCell(targets[i], j, k, board);
				}
			}	
		}
	}
}
//
//
//
//sets values of a row given the row number
//
void Sudoku::setRow(std::vector<int> row, int pos, std::vector<std::vector<int>>& board)
{
	for (int i = 0; i < dimension; ++i)
	{
		setCell(row[i], pos, i, board);
	}
}
//
//
//sets values of a column given the col number
//
void Sudoku::setCol(std::vector<int> col, int pos, std::vector<std::vector<int>>& board)
{
	for (int i = 0; i < dimension; ++i)
	{
		setCell(col[i], i, pos, board);
	}
}
//
//
//
//
//
//return the value of a cell
int Sudoku::getCell(int row, int col, std::vector<std::vector<int>> board)
{
	return board[row][col];
}

//
// returns a vector with the values of a row
//
std::vector<int> Sudoku::getRow(int pos, std::vector<std::vector<int>> board)
{
	std::vector<int> row;

	for (int i = 0; i < dimension; i++)
	{
		row.push_back(board[pos][i]);
	}

	return row;
}
//
//
// returns a vector with the values of a column
//
std::vector<int> Sudoku::getCol(int pos, std::vector<std::vector<int>> board)
{
	std::vector<int> col;

	for (int i = 0; i < dimension; i++)
	{
		col.push_back(board[i][pos]);
	}

	return col;
}
//
//
//
//
//
//
//
// returns a vector with the values of a box
std::vector<int> Sudoku::getBox(int pos, std::vector<std::vector<int>> board)
{
	std::vector<int> box;
	int step = sqrtl(dimension);
	int start_row = (pos / step) * step;
	int start_col = (pos % step) * step;
	
	for (int i = start_row; i < start_row + step; ++i)
	{
		for (int j = start_col; j < start_col + step; ++j)
		{
			box.push_back(board[i][j]);
		}
	}	
	
	return box;
}
//
//
//
//
//check if the Sudoku is valid
bool Sudoku::checkSudoku(std::vector<std::vector<int>> board)
{
	bool valid {true};

	// check rows
	for (int i = 0; i < dimension; ++i) {
		if (! checkRow(i, board)) {
			valid = false;
			break;
		}
	}
	// check cols
		for (int i = 0; i < dimension; ++i) {
			if (! checkCol(i, board)) {
				valid = false;
				break;
			}
		}
		// check boxes
		for (int i = 0; i < dimension; ++i) {
			if (! checkBox(i, board)) {
				valid = false;
				break;
			}
		}

	return valid;
}
//
//
//
//checks if a row makes any conflict in the board
bool Sudoku::checkRow(int pos, std::vector<std::vector<int>> board)
{
	std::vector<int> row = getRow(pos, board);
	bool valid {true};
	
	//checks if all sudoku numbers are present in the row
	for (long unsigned int i = 0; i < sudoku_numbers.size(); ++i)
	{
		if (count( row.begin(), row.end(), sudoku_numbers[i]) != 1 )
		{
			valid = false;
			break;
		}
	}

	//checks if the row makes any conflict in the board
	if (valid)
	{
		for (int i = 0; i < dimension; ++i) //iterates over the given row elements
		{
			for (int j = 0; j < dimension; ++j) //iterates over the j column 
			{
				if (j != pos && row[i] == getCell(j,i, board))
				{
					valid = false;
					break;
				}
			}
			if (!valid)  break;
		}
	}

	return valid;
}



//checks if a col makes any conflict in the board
bool Sudoku::checkCol(int pos, std::vector<std::vector<int>> board)
{
	std::vector<int> col = getCol(pos, board);
	bool valid {true};
	
	//checks if all sudoku numbers are present in the col
	for (long unsigned int i = 0; i < sudoku_numbers.size(); ++i)
	{
		if (count( col.begin(), col.end(), sudoku_numbers[i]) != 1 )
		{
			valid = false;
			break;
		}
	}

	//checks if the row makes any conflict in the board
	if (valid)
	{
		for (int i = 0; i < dimension; ++i) //iterates over the given column elements
		{
			for (int j = 0; j < dimension; ++j) //iterates over the j row 
			{
				if (j != pos && col[i] == getCell(i,j, board))
				{
					valid = false;
					break;
				}
			}
			if (!valid)  break;
		}
	}

	return valid;
}

//only checks if all the sudoku numbers are in the box
bool Sudoku::checkBox(int pos, std::vector<std::vector<int>> board)
{
	std::vector<int> box = getBox(pos, board);
	bool valid {true};

	for (long unsigned int i = 0; i < sudoku_numbers.size(); ++i) {
		if ( count(box.begin(), box.end(), sudoku_numbers[i]) != 1 )
		{
			valid = false;
			break;
		}
	}

	return valid;
}
//
//
//
void Sudoku::printBoard(const std::vector<std::vector<int>>& board) const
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
//
//
//
// public member functions
//
// prints the full and hints boards
//
void Sudoku::printFullBoard() { printBoard(full_board); }
//
void Sudoku::printHintsBoard() { printBoard(hints_board); }
//
//
// Getters
//
int Sudoku::getDimension() { return dimension; }
//
int Sudoku::getHints() { return hints; }
//
std::vector<std::vector<int>> Sudoku::getFullBoard() { return full_board; }
//
std::vector<std::vector<int>> Sudoku::getHintsBoard() { return hints_board; }
//
//
//
//
// Solves an n x n Sudoku (n = 4, 9, 16, 25, ..., 81; n must be a perfect square)
// using Knuth's Dancing Links (Algorithm X).
// `board` holds 0 for empty cells and 1..n for given values.
// Returns the solved board, or an empty vector if the input is invalid
// or the puzzle has no solution.
//
std::vector<std::vector<int>> Sudoku::solveSudoku(int n, const std::vector<std::vector<int>>& board)
{
    // ---- Validate input -------------------------------------------------
    int s = static_cast<int>(std::lround(std::sqrt(static_cast<double>(n))));
    if (n < 4 || s * s != n) return {};
    if (static_cast<int>(board.size()) != n) return {};
    for (const auto& row : board) {
        if (static_cast<int>(row.size()) != n) return {};
        for (int v : row)
            if (v < 0 || v > n) return {};
    }

    // ---- Constraint columns ---------------------------------------------
    // 0 .. n*n-1       : cell (r,c) has a digit
    // n*n .. 2n*n-1    : row r contains digit d
    // 2n*n .. 3n*n-1   : column c contains digit d
    // 3n*n .. 4n*n-1   : box b contains digit d
    const int nn = n * n;
    const int numCols = 4 * nn;

    // Node 0 = root, nodes 1..numCols = column headers, the rest = matrix nodes.
    std::vector<int> L, R, U, D, Col, Size, RowCode;
    const int estNodes = 1 + numCols + 4 * nn * n;
    L.reserve(estNodes); R.reserve(estNodes); U.reserve(estNodes);
    D.reserve(estNodes); Col.reserve(estNodes); RowCode.reserve(estNodes);
    Size.assign(numCols + 1, 0);

    // Headers (including the root at index 0), circular horizontally.
    for (int i = 0; i <= numCols; ++i) {
        L.push_back(i == 0 ? numCols : i - 1);
        R.push_back(i == numCols ? 0 : i + 1);
        U.push_back(i);
        D.push_back(i);
        Col.push_back(i);
        RowCode.push_back(-1);
    }

    // Adds one candidate (r, c, d) as a row of 4 linked nodes.
    auto addOption = [&](int r, int c, int d) {
        const int b = (r / s) * s + (c / s);
        const int cols[4] = {
            1 + r * n + c,
            1 + nn + r * n + d,
            1 + 2 * nn + c * n + d,
            1 + 3 * nn + b * n + d
        };
        const int code = (r * n + c) * n + d;
        const int first = static_cast<int>(L.size());
        for (int k = 0; k < 4; ++k) {
            const int node = first + k;
            const int col = cols[k];
            L.push_back(k == 0 ? first + 3 : node - 1);
            R.push_back(k == 3 ? first : node + 1);
            // Insert at the bottom of the column.
            U.push_back(U[col]);
            D.push_back(col);
            D[U[col]] = node;
            U[col] = node;
            Col.push_back(col);
            RowCode.push_back(code);
            ++Size[col];
        }
    };

    for (int r = 0; r < n; ++r) {
        for (int c = 0; c < n; ++c) {
            if (board[r][c] != 0) {
                addOption(r, c, board[r][c] - 1);
            } else {
                for (int d = 0; d < n; ++d) addOption(r, c, d);
            }
        }
    }

    // ---- Dancing links primitives ---------------------------------------
    auto cover = [&](int c) {
        L[R[c]] = L[c];
        R[L[c]] = R[c];
        for (int i = D[c]; i != c; i = D[i])
            for (int j = R[i]; j != i; j = R[j]) {
                U[D[j]] = U[j];
                D[U[j]] = D[j];
                --Size[Col[j]];
            }
    };

    auto uncover = [&](int c) {
        for (int i = U[c]; i != c; i = U[i])
            for (int j = L[i]; j != i; j = L[j]) {
                ++Size[Col[j]];
                U[D[j]] = j;
                D[U[j]] = j;
            }
        L[R[c]] = c;
        R[L[c]] = c;
    };

    // ---- Search ---------------------------------------------------------
    std::vector<int> solution;
    solution.reserve(nn);

    std::function<bool()> search = [&]() -> bool {
        if (R[0] == 0) return true;  // all constraints satisfied

        // Choose the column with the fewest remaining options (S heuristic).
        int best = R[0];
        for (int c = R[0]; c != 0; c = R[c]) {
            if (Size[c] < Size[best]) {
                best = c;
                if (Size[c] <= 1) break;
            }
        }
        if (Size[best] == 0) return false;

        cover(best);
        for (int row = D[best]; row != best; row = D[row]) {
            solution.push_back(row);
            for (int j = R[row]; j != row; j = R[j]) cover(Col[j]);

            if (search()) return true;

            for (int j = L[row]; j != row; j = L[j]) uncover(Col[j]);
            solution.pop_back();
        }
        uncover(best);
        return false;
    };

    if (!search()) return {};

    // ---- Build the result -----------------------------------------------
    std::vector<std::vector<int>> result(n, std::vector<int>(n, 0));
    for (int node : solution) {
        const int code = RowCode[node];
        const int d = code % n;
        const int cell = code / n;
        result[cell / n][cell % n] = d + 1;
    }
    return result;
}
//
//
//
//
std::vector<std::vector<int>> Sudoku::getSolvedBoard()
{
	if (!was_solved)
	{
		setSolvedBoard();
	}
	
	return solved_board;
}
//
//
void Sudoku::setSolvedBoard()
{
	solved_board = solveSudoku(dimension,hints_board);
	was_solved = true;
}
//
//
void Sudoku::printSolvedBoard()
{
	if (!was_solved)
	{
		setSolvedBoard();
	}
	
	printBoard(solved_board);
}
//
