#pragma once

#ifndef NMBPETOKENIZER_H

#define NMBPETOKENIZER_H

#include <string>

class nmbpeTokenizer {
public:
	bool train(const std::string& fileName, int qMerge, int maxTokens);
	bool tokenize(const std::string& fileName);
	bool translate(const std::string& fileName, int spChars);
};
#endif