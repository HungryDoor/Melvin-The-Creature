#include "nmbpeTokenizer.h"

#include <nlohmann/json.hpp>
using json = nlohmann::json;

#include <iostream>
#include <fstream>
#include <unordered_map>
#include <vector>
#include <string>
#include <queue>

using namespace std;

bool nmbpeTokenizer::train(const std::string& fileName, int qMerge, int maxTokens){
	
	//declare vars
	char daChar;
	int daAscii = 256;
	int asciiOffset = 0;
	int oldTokenNum = 0;
	
	string daStar;
	string token1;
	string token2;
	string tokenKey;
	
	string daEnd = "(.E.O.F.)";
	
	queue<string> newTokens;

	//declare objects
	//characters -> [occurences, ascii key]
	unordered_map<string, array<int,2>> tokennaStone;
	
	//the full text
	queue<string> daText;
	
	//take text input and be sure to put space/EOW and EOT
	ifstream file(fileName, ios::binary);
	
	if (!file){
		cerr << fileName + " not found.\n";
		return false;
	}
	
	// place characters into readable object
	while (file.get(daChar)){
		
		if ((unsigned char)daChar > 0x80){
			cout << "Removing Invalid Character: " << daChar << endl;
		}
		else{
			//make char into string
			daStar.assign(1,daChar);
			
			//store char in vector
			daText.push(daStar);
			
			//increase count of char
			tokennaStone[daStar][0]++;
		}
	} 
	
	//set ascii values for all input characters
	for (int n = 0; n < 256; n++){
		
		daStar.assign(1,n);
		
		if (tokennaStone.count(daStar) == 1){
			//store ascii value of character
			tokennaStone[daStar][1] = n;
		}
	}
	
	//set last 2 codes to EOT (token1 && token2)
	daText.push("(.E.O.F.)");
	
	//close reading file
	file.close();
	
	//make sure tokennaStone does not exceed max
	while (tokennaStone.size() <= maxTokens){
		queue<string> tooManyTokens;

		//---counting-number-of-each-token-pair---
		
		//get 2 tokens. Make 1 theoretical key for first loop
		token1 = daText.front();
		daText.pop();
		
		token2 = daText.front();
		daText.pop();
		
		tokenKey = token1 + token2;
		
		//ends when token1 or token2 == "(.E.O.F.)"
		while(true){
			
			//increase count of token.
			if (tokennaStone.count(tokenKey) == 1){
				tokennaStone[tokenKey][0]++;
			}
			
			//skip if space is last for word purposes
			else if (token2[0] == ' ' ){}
			else if (token2[0] == '\n'){
				token2[0] = ' ';
			}
			//make new if needed.
			else {
				if (tokennaStone.size() >= maxTokens){
					tooManyTokens.push(tokenKey);
				}
				tokennaStone.insert({tokenKey, {1,daAscii}});
				newTokens.push(tokenKey);
				daAscii++;
			}
			
			//shift over 1
			daText.push(token1);
			token1 = token2;
			
			//also, check if token2 is "(.E.O.F.)"
			token2 = daText.front();
			daText.pop();
			if (token2 == "(.E.O.F.)"){
				daText.push(token1);
				daText.push("(.E.O.F.)");
				break;
			}
			
			tokenKey = token1 + token2;
			
		}
		
		//---counting-number-of-each-token-pair-end---
		
		
		//check if any frequencies are less than qMerge. 
		//if so, erase entry.
		while (newTokens.empty() == false){
			//cout << "Checking : " << newTokens.front() << endl;
			tokenKey = newTokens.front();
			newTokens.pop();
			
			//delete if not common enough
			if (tokennaStone[tokenKey][0] < qMerge){
				tokennaStone.erase(tokenKey);
				asciiOffset++;
			}
			//offset 'ascii' value to line up with others
			else{
				tokennaStone[tokenKey][1] -= asciiOffset;
			}
			
		}
		
		//if there are too many tokens, remove until desired
		if (tokennaStone.size() > maxTokens){
			        if (tokennaStone.size() > maxTokens){
            while (tokennaStone.size() > maxTokens){
                if (tooManyTokens.empty()){
                    cerr << "Unable to enforce maxTokens while training.\n";
                    return false;
                }

                tokenKey = tooManyTokens.front();
                tooManyTokens.pop();

                auto removed = tokennaStone.find(tokenKey);
                if (removed == tokennaStone.end()){
                    continue;
                }

                int removedAscii = removed->second[1];
                tokennaStone.erase(removed);

                for (auto& entry : tokennaStone){
                    if (entry.second[1] > removedAscii){
                        entry.second[1]--;
                    }
                }
                daAscii--;
            }
        }
		}
		
		//if no new tokens were made, quit
		cout << "\nNew Tokens : " << tokennaStone.size() - oldTokenNum << endl;
		if (tokennaStone.size() == oldTokenNum){
			break;
		}
		oldTokenNum = tokennaStone.size();
		
		//fix true next ascii values to match offset
		daAscii -= asciiOffset;
		asciiOffset = 0;
		
		//if entry is frequent enough, replace current letters with new tokens
		token1 = daText.front();
		daText.pop();
		token2 = daText.front();
		daText.pop();
		
		//also ends if token1 or token2 == "(.E.O.F.)"
		while (true){
			tokenKey = token1 + token2;
			
			//push merged token if merged version exists
			if (tokennaStone.count(tokenKey) == 1){
				daText.push(tokenKey);
				
				//ready next loop
				token1 = daText.front();
				daText.pop();
				if (token1 == "(.E.O.F.)"){
					daText.push(token1);
					break;
				}
				
				//also, ready token2 :)
				token2 = daText.front();
				daText.pop();
				if (token2 == "(.E.O.F.)"){
					daText.push(token1);
					daText.push("(.E.O.F.)");
					break;
				}
			}
			
			//no merge => move over
			else{
				//ready next loop
				daText.push(token1);
				token1 = token2;
				
				//also, ready token2 :)
				token2 = daText.front();
				daText.pop();
				if (token2 == "(.E.O.F.)"){
					daText.push(token1);
					daText.push("(.E.O.F.)");
					break;
				}
			}
			
		}
	
	}
	
	//output the tokennaStone as a json file
	ofstream tokennaFile("Melvin'sMind.json");
	json daTablet;
	
	//insert special case tokens
	tokennaStone.insert({"(.ERROR.)", {1, 0}});
	tokennaStone.insert({"(.E.O.F.)", {1, 3}});
	
	vector<string> jsonAlpha(tokennaStone.size());
	int toNum = 0;
	
	//iterate through unordered map and store each in vector
	for (auto e : tokennaStone){
		//cout << e.first << " " << e.second[1] << endl;
		jsonAlpha[toNum] = e.first;//daTablet[e.first];
		toNum++;
	}
	
	//sort alphabetically 
	sort(jsonAlpha.begin(), jsonAlpha.end());
	
	//iterate through map again and change values
	toNum = 0;
	for (auto e : tokennaStone){
		//cout << e.first << " " << e.second[1] << endl;
		daTablet[jsonAlpha[toNum]] = toNum;
		toNum++;
	}
	//daTablet[e.first] = e.second[1];
	
	tokennaFile << daTablet.dump(4,' ',true) << endl; 
	
	cout << "\nTraining Successful\n";
	
	return true;

} //end of train function




bool nmbpeTokenizer::tokenize(const std::string& fileName){

	//declare vars
	int mergeNum = 1;
	char inChar;
	
	//stores characters to translate
	string token1;
	string token2;
	string tokenKey;
	string tokenStar;
	
	string daEnd = "(.E.O.F.)";
	
	//the text to tokenize
	queue<string> tokenText;
	
	//tokennaStone: turns strings into ascii
	unordered_map <string, int> tokennaStone;
	
	//take text input and be sure to put space/EOW and EOT
	ifstream file(fileName);
	
	if (!file){
		cerr << fileName + " not found.\n";
		return false;
	}
	
	// place characters into readable object
	while (file.get(inChar)){
		
		if ((unsigned char)inChar > 0x80){
			cout << "Removing Invalid Character: " << inChar << endl;
		}
		else{
			//make char into string
			tokenStar.assign(1, inChar);
			
			//store char in vector
			tokenText.push(tokenStar);
		}
	} 
	
	//set last code to EOT
	tokenText.push("(.E.O.F.)");
	
	//cleaning up
	file.close();
	
	//read in Melvin'sMind
	ifstream jFile("Melvin'sMind.json");
	
	if (!jFile){
		cerr << "Please train Melvin again...\n";
		return false;
	}
	json jData;
	jFile >> jData;
	
	//iterate through all entries in json tokennaStone
	for (auto r = jData.begin(); r != jData.end(); ++r){
		tokennaStone.insert({r.key(), r.value()});
	}
	
	//read through tokenText and output ascii values into new file
	ofstream outFile("Melvin'sThoughts.txt");
	
	while (mergeNum > 0){
		
		//cout << endl << "Merges : " << mergeNum << endl;
		//ready token1
		token1 = tokenText.front();
		tokenText.pop();
		
		mergeNum = 0;
		
		while (true){
			//set token2 to next entry
			//if any token is ␃, end loop and check merges
			token2 = tokenText.front();
			tokenText.pop();
			if (token2 == "(.E.O.F.)"){
				tokenText.push(token1);
				tokenText.push("(.E.O.F.)");
				break;
			}
			
			
			tokenKey = token1 + token2;
			
			//see if tokens combinded are in toketta stone
			if (tokennaStone.count(tokenKey) == 1){
				tokenText.push(tokenKey);
				mergeNum++;
				
				//set token1 to next entry
				token1 = tokenText.front();
				tokenText.pop();
				if (token1 == "(.E.O.F.)"){
					tokenText.push("(.E.O.F.)");
					break;
				}
				
			}
			
			//if not, loop as is translation & move on
			else{
				tokenText.push(token1);
				token1 = token2;
			}
		}
	}
	
	//print out all the merged stuff
	while (tokenText.empty() == false){
		token1 = tokenText.front();
		tokenText.pop();
		outFile << tokennaStone[token1] << " ";
	}
	
	//more cleaning
	outFile.close();
	jFile.close();
	
	//cout << "\nTokenizing Successful\n";
	return true;
}//end of tokenize function




bool nmbpeTokenizer::translate(const std::string& fileName, int spChars){
	
	//if they would like special tokens displayed, make 1. else, 0.
	spChars *= -100;
	
	//the ascii number in question
	int asciiNum;
	
	//to help name files
	string nameMaker;
	
	//stores tokenized ascii data
	vector<int> daNums;
	
	//inverted tokennaStone: turns ascii into strings
	unordered_map <int, string> sokennaTone;
	
	//make new variable to erase characters from input string.
	//used to make new file name.
	nameMaker = fileName;
	
	//connect to number file to read in
	ifstream daFile(fileName);
	
	if (!daFile){
		cerr << fileName + " not found.\n";
		return false;
	}
	
	//read in the tokennaStone
	ifstream jFile("Melvin'sMind.json");
	
	if (!jFile){
		cerr << "Please train Melvin...\n";
		return false;
	}
	json jData;
	jFile >> jData;
	
	//iterate through all entries in json tokennaStone
	for (auto r = jData.begin(); r != jData.end(); ++r){
		sokennaTone.insert({r.value(), r.key()});
	}
	
	//load tokenized data
	//if they would like special tokens, spChars will be -100
	while (daFile >> asciiNum){
		if (asciiNum > spChars){
			daNums.push_back(asciiNum);
		}
	}
	
	//iterate through tokenized data and translate it
	ofstream outFile("Melvin'sWiseWords.txt");
	for (int y = 0; y < daNums.size(); y++){
		outFile << sokennaTone.at(daNums[y]);
	}
	
	//close up all the files
	outFile.close();
	jFile.close();
	daFile.close();
	
	//cout << "\nTranslating Successful\n";

}
