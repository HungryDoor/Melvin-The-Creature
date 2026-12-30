#pragma once

#ifndef MAYSNN_H

#define MAYSNN_H

#include <string>

class maysNN {
public:
	int toUse(double largestAscii);
	int toTrain(double largestAscii);
	int setLayers(int setInputNum, int setHideNum);
};
#endif