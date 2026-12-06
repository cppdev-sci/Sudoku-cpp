<img width="843" height="481" alt="front" src="https://github.com/user-attachments/assets/f4227afd-d4d8-45a1-a951-84bde28a0aad" />

# Sudoku-cpp

A simple C++ console Sudoku.
This project started as a simple C++ programming practice. I'm still learning and practicing, so put this project open to the community to keep learning from others.
A this initial stage, there are 3 classes.
"Sudoku" class is intended to generate a valid Sudoku with the Ring Shift method and succesive random symmetry operations, and expose very basic methods.
The "Sudoku" class also includes the Knuth's Dancing Link method (Algorithm X, thanks Claude!) to solve an incomplete Sudoku board, but is no useful in the context of the game because it may find solutions other's than the initially generated with the Ring Shift method.
A second class called "sudokuPlay" is intended to manage the Sudoku in the main program (game).
The third class is ascii-fonts from [codewithnick](https://github.com/codewithnick/ascii-art), to print stylized text, very beatifull.

# Features
- It can generate playable n x n Sudoku boards, where n = 4, 9, 16, 25, 36, 49, 64 or 81 play.
- Simple C++ implementation of the classes ready to play on console.

# Classes capabilities
The relevant class to use is named "sudokuPlay", which uses an instaniation of another class called (guess what!) "Sudoku".
Any generated Sudoku board, lives inside the classes as a 2D vector.
A Sudoku object may be instaniated with 0, 1 or two arguments:
- With zero arguments the generated board will have 9x9 cells and 17 hints.
- If one argument is passed, it will be the size of the board, and the hints will be set automatically based on known theory:
  4 hints for n=4, 17-20 hints for n=9, 15-64 hints for n=16, 24-156 hints for n=25, 35-324 hints for n=36, 48-600 hints for n=49, 63-1024 hints for n=64 and 80-1640 hints for n=81.
- With 2 arguments you can specify the size and the number of hints.
- The "sudokuPlay" class has a public interface to be managed in a very simple way in an implementation: it has ascii text methods to print relevant messages, it can print and update the boards during the game.

# Compilation command line
g++ -std=c++23 -o you-binary-name Sudoku-cpp_v.0.5.cpp Sudoku.cpp sudokuPlay.cpp printASCII.cpp




