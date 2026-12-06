<img width="843" height="481" alt="front" src="https://github.com/user-attachments/assets/f4227afd-d4d8-45a1-a951-84bde28a0aad" />

# Sudoku-cpp

A simple C++ console Sudoku
This project started as a simple C++ programming practice. I'm still learning practicing so put this project open to the community to keep learning from others.
A this initial stage, there are 3 classes.
"Sudoku" class is intended to generate a valid Sudoku with the Ring Shift method, and expose very basic methods.
A second class called "sudokuPlay" is intended to manage the Sudoku in the main program (game).
The third class is ascii-fonts from [codewithnick](https://github.com/codewithnick/ascii-art), to print stylized text, very beatifull.

# Features
- It can generate 4x4, 9x9, 16x16, 25x25, 36x36, 49x49, 64x64 and 81x81 Sudoku boards to play.
- Simple C++ implementation of the classes ready to play on console.

# Classes capabilities
The relevant class to use is named sudokuPlay, which uses an instaniation of another class called (guess what!) "Sudoku".
Any generated Sudoku board, lives inside the classes as a 2D vector.
A Sudoku object may be instaniated with 0, 1 or two arguments:
- With zero arguments the generated board will have 9x9 cells and 17 hints.
- If one argument is passed, it will be the size of the board, and the hints will be set automatically based on known theory:
  4 hints for 4x4 board
  17-20 hints for 9x9 board
  15-64 hints for 16x16 board
  24-156 hints for 25x25 board
  35-324 hints for 36x36 board
  48-600 hints for 49x49 board
  63-1024 hints for 64x64 board
  and
  80-1640 hints for 81x81 board
- With 2 arguments you can specify the size and the number of hints.
