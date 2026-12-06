/*
 * printASCII.cpp
 *
 *  Created on: Jul 3, 2026
 *      Author: prophet
 */

#include "printASCII.h"
#include <iostream>
#include <string> 
#include "Ascii.h"

using namespace ascii;

printASCII::printASCII() {
	// TODO Auto-generated constructor stub

}

printASCII::~printASCII() {
	// TODO Auto-generated destructor stub
}

void printASCII::text(std::string text, std::string font_name)
{
	if (font_name == "boomer")
	{
		Ascii font = Ascii(boomer);
		font.print(text); 
	}
	
	if (font_name == "small")
	{
		Ascii font = Ascii(small);
		font.print(text);
	}
	
	if (font_name == "sevenstar")
	{
		Ascii font = Ascii(sevenstar);
		font.print(text);
	}
	
	if (font_name == "carlos")
	{
		Ascii font = Ascii(carlos);
		font.print(text);
	}

	if (font_name == "straight")
	{
		Ascii font = Ascii(straight);
		font.print(text);
	}

	if (font_name == "starwar")
	{
		Ascii font = Ascii(starwar);
		font.print(text);
	}
	
	if (font_name == "amongus")
	{
		Ascii font = Ascii(amongus);
		font.print(text);
	}

	if (font_name == "banner")
	{
		Ascii font = Ascii(banner);
		font.print(text);
	}
	
	if (font_name == "drpepper")
	{
		Ascii font = Ascii(drpepper);
		font.print(text);
	}

	if (font_name == "block")
	{
		Ascii font = Ascii(block);
		font.print(text);
	}
}

void printASCII::smileyFace()
{
	std::cout << std::endl;
	std::cout << "      @@@@            @@@@" << std::endl;
	std::cout << "     @@@@@@          @@@@@@" << std::endl;
	std::cout << "     @@@@@@          @@@@@@" << std::endl;
	std::cout << "      @@@@            @@@@" << std::endl;
	std::cout << "" << std::endl;
	std::cout << "" << std::endl;
	std::cout << "" << std::endl;
	std::cout << "@                             @" << std::endl;
	std::cout << " @@                         @@" << std::endl;
	std::cout << "   @@@                   @@@" << std::endl;
	std::cout << "      @@@@@         @@@@@" << std::endl;
	std::cout << "         @@@@@@@@@@@@@" << std::endl;
}

void printASCII::exit()
{
	std::cout << "     / \\" << std::endl;
	std::cout << "    / _ \\" << std::endl;
	std::cout << "   | / \\ |" << std::endl;
	std::cout << "   ||   || _______" << std::endl;
	std::cout << "   ||   || |\\     \\" << std::endl;
	std::cout << "   ||   || ||\\     \\" << std::endl;
	std::cout << "   ||   || || \\    |" << std::endl;
	std::cout << "   ||   || ||  \\__/" << std::endl;
	std::cout << "   ||   || ||   ||" << std::endl;
	std::cout << "    \\\\_/ \\_/ \\_//" << std::endl;
	std::cout << "   /   _     _   \\" << std::endl;
	std::cout << "  /               \\" << std::endl;
	std::cout << "  |    O     O    |" << std::endl;
	std::cout << "  |   \\  ___  /   |" << std::endl;
	std::cout << " /     \\ \\_/ /     \\" << std::endl;
	std::cout << "/  -----  |  -----  \\" << std::endl;
	std::cout << "|     \\__/|\\__/     |" << std::endl;
	std::cout << "\\       |_|_|       /" << std::endl;
	std::cout << " \\_____       _____/" << std::endl;
	std::cout << "       \\     /" << std::endl;
	std::cout << "       |     |" << std::endl;
}

void printASCII::youLost()
{
	std::cout << "                          oooo$$$$$$$$$$$$oooo" << std::endl;
	std::cout << "                      oo$$$$$$$$$$$$$$$$$$$$$$$$o" << std::endl;
	std::cout << "                   oo$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$o         o$   $$ o$" << std::endl;
	std::cout << "   o $ oo        o$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$o       $$ $$ $$o$" << std::endl;
	std::cout << "oo $ $ \"$      o$$$$$$$$$    $$$$$$$$$$$$$    $$$$$$$$$o       $$$o$$o$" << std::endl;
	std::cout << "\"$$$$$$o$     o$$$$$$$$$      $$$$$$$$$$$      $$$$$$$$$$o    $$$$$$$$" << std::endl;
	std::cout << "  $$$$$$$    $$$$$$$$$$$      $$$$$$$$$$$      $$$$$$$$$$$$$$$$$$$$$$$" << std::endl;
	std::cout << "  $$$$$$$$$$$$$$$$$$$$$$$    $$$$$$$$$$$$$    $$$$$$$$$$$$$$  \"\"\"$$$" << std::endl;
	std::cout << "   \"$$$""""$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$     \"$$$" << std::endl;
	std::cout << "    $$$   o$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$     \"$$$o" << std::endl;
	std::cout << "   o$$\"   $$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$       $$$o" << std::endl;
	std::cout << "   $$$    $$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$" "$$$$$$ooooo$$$$o" << std::endl;
	std::cout << "  o$$$oooo$$$$$  $$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$   o$$$$$$$$$$$$$$$$$" << std::endl;
	std::cout << "  $$$$$$$$\"$$$$   $$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$     $$$$""""""""" << std::endl;
	std::cout << " \"\"\"\"       $$$$    \"$$$$$$$$$$$$$$$$$$$$$$$$$$$$\"      o$$$" << std::endl;
	std::cout << "            \"$$$o     \"\"\"$$$$$$$$$$$$$$$$$$\"$$\"         $$$" << std::endl;
	std::cout << "              $$$o          \"$$\"\"$$$$$$\"\"\"\"           o$$$" << std::endl;
	std::cout << "               $$$$o                 oo             o$$$\"" << std::endl;
	std::cout << "                \"$$$$o      o$$$$$$o\"$$$$o        o$$$$" << std::endl;
	std::cout << "                  \"$$$$$oo     ""$$$$o$$$$$o   o$$$$\"\"" << std::endl;
	std::cout << "                     \"\"$$$$$oooo  \"$$$o$$$$$$$$$\"\"\"" << std::endl;
	std::cout << "                        \"\"$$$$$$$oo $$$$$$$$$$" << std::endl;
	std::cout << "                                \"\"\"\"$$$$$$$$$$$" << std::endl;
	std::cout << "                                    $$$$$$$$$$$$" << std::endl;
	std::cout << "                                     $$$$$$$$$$\"" << std::endl;
	std::cout << "                                       \"$$$\"" << std::endl;
}

void printASCII::difficulty()
{
	std::cout << " ____________________" << std::endl;
	std::cout << "/                    \\" << std::endl;
	std::cout << "|    Select level    |" << std::endl;
	std::cout << "|    of difficulty   |" << std::endl;
	std::cout << "\\____________________/" << std::endl;
	std::cout << "         !  !" << std::endl;
	std::cout << "         !  !" << std::endl;
	std::cout << "         L_ !" << std::endl;
	std::cout << "        / _)!" << std::endl;
	std::cout << "       / /__L" << std::endl;
	std::cout << " _____/ (____)" << std::endl;
	std::cout << "        (____)" << std::endl;
	std::cout << " _____  (____)" << std::endl;
	std::cout << "      \\_(____)" << std::endl;
	std::cout << "         !  !" << std::endl;
	std::cout << "         !  !" << std::endl;
	std::cout << "         \\__/" << std::endl;
}

void printASCII::cat1()
{
	std::cout << "      /\\_/\\" << std::endl;
	std::cout << " /\\  / o o \\" << std::endl;
	std::cout << "//\\\\ \\~(*)~/" << std::endl;
	std::cout << "`  \\/   ^ /" << std::endl;
	std::cout << "   | \\|| ||  Not" << std::endl;
	std::cout << "   \\ '|| ||  good..." << std::endl;
	std::cout << "    \\)()-())" << std::endl;
}

void printASCII::coco()
{
	std::cout << "                        _ ___                /^^\\ /^\\  /^^\\_" << std::endl;
	std::cout << "            _          _@)@) \\            ,,/ '` ~ `'~~ ', `\\." << std::endl;
	std::cout << "          _/o\\_ _ _ _/~`.`...'~\\        ./~~..,'`','',.,' '  ~:" << std::endl;
	std::cout << "         / `,'.~,~.~  .   , . , ~|,   ,/ .,' , ,. .. ,,.   `,  ~\\_" << std::endl;
	std::cout << "        ( ' _' _ '_` _  '  .    , `\\_/ .' ..' '  `  `   `..  `,   \\_" << std::endl;
	std::cout << "         ~V~ V~ V~ V~ ~\\ `   ' .  '    , ' .,.,''`.,.''`.,.``. ',   \\_" << std::endl;
	std::cout << "YOU WON!  _/\\ /\\ /\\ /\\_/, . ' ,   `_/~\\_ .' .,. ,, , _/~\\_ `. `. '.,  \\_" << std::endl;
	std::cout << "         < ~ ~ '~`'~'`, .,  .   `_: ::: \\_ '      `_/ ::: \\_ `.,' . ',  \\_" << std::endl;
	std::cout << "          \\ ' `_  '`_    _    ',/ _::_::_ \\ _    _/ _::_::_ \\   `.,'.,`., \\-,-,-,_,_," << std::endl;
	std::cout << "           `'~~ `'~~ `'~~ `'~~  \(_)(_)(_)/  `~~' \(_)(_)(_)/ ~'`\\_.._,._,'_;_;_;_;_;" << std::endl;
}