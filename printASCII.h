/*
 * printASCII.h
 *
 *  Created on: Jul 3, 2026
 *      Author: prophet
 */


 
#ifndef PRINTASCII_H_
#define PRINTASCII_H_

#include <string> 
//#include "Ascii.h"

class printASCII {
public:
	printASCII();
	virtual ~printASCII();
	void text(std::string, std::string);
	void smileyFace();
	void exit();
	void youLost();
	void difficulty();
	void cat1();
	void coco();
};

#endif /* PRINTASCII_H_ */
