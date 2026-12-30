//Noah Mays
//December 2nd, 2026
//Testing how well a prediction NN can work
//using only the NN and the Tokenizer made in
//COSC 4963
// run it using the following: g++ maysFinalDriver.cpp maysNN.cpp nmbpeTokenizer.cpp -Ijson-develop/include -o melvinTime

#include "maysNN.h"
#include "nmbpeTokenizer.h"
#include <nlohmann/json.hpp>
using json = nlohmann::json;

#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>

using namespace std;

int main(){
	
	//declare objects from other files
	nmbpeTokenizer daTknz;
	maysNN daNN;
	
	//declare vars
	int daChoice, tokenFreq, maxTokens, contextWind;
	double bigAscii = 1.0;
	string hisKnowledge, userResponce;
	unordered_map<int, string> melMind;
	
	//read in Melvin'sMind
	ifstream jFile("Melvin'sMind.json");
	
	if (!jFile){
		cerr << "Please train Melvin again...\n";
		return false;
	}
		
	json jData;
	jFile >> jData;
	
	//compute the largest ascii value a token can have
	//to convert double values in NN to tokens
	bigAscii = (jData.size() * 1.0);
	cout << bigAscii << endl;
	
	cout << "\nWould you like to Train or Talk to Melvin?\n0 = Train\n1 = Talk\n\nPlease input 0 or 1: ";
	cin >> daChoice;
	getline(cin, userResponce); //yoinks the \n
	if (daChoice == 0){
		
		//input the file Melvin should read and try to understand
		cout << "Input a file name you would like him to read.\nHis knowledge and vocabulary will be based upon it.\nInput .txt file name: ";
		cin >> hisKnowledge;
		
		cout << "\nHow many instances should it take for him to memorize a token?\nHow many instances of a token (int): ";
		cin >> tokenFreq;
		
		cout << "\nHow many tokens should he try to learn?\nMax tokens learned (int): ";
		cin >> maxTokens;
		
		cout << "\nOn a scale from 1 to 20, how much should he keep track of when talking?\nInput int from 1 to 20: ";
		cin >> contextWind;
		
		//train the tokenizer based on the input text.
		//then, tokenize the input text to be used in the NN training
		daNN.setLayers(contextWind, contextWind * 2);
		daTknz.train(hisKnowledge, tokenFreq, maxTokens);
		daTknz.tokenize(hisKnowledge);
		
		daNN.toTrain(bigAscii);
	}
	else if (daChoice == 1){
		
		cout << "\nMelvin is now online. Type 'quit' to finish conversation.\nGo ahead and say hello!\n\n";

		
		while(true){
			//iterate through all entries in json melMind
			for (auto r = jData.begin(); r != jData.end(); ++r){
				melMind.insert({r.value(), r.key()});
			}
			
			ofstream melHears("Melvin'sThoughts.txt");
			
			cout << "User   : ";
			
			getline(cin, userResponce);
			//cin >> userResponce;
			
			melHears << userResponce << endl;

			if (userResponce == "quit"){
				break;
			}
			melHears.close();
			
			daTknz.tokenize("Melvin'sThoughts.txt");
			
			daChoice = daNN.toUse(bigAscii);
			
			cout << "Melvin : " << melMind[daChoice] << endl << endl;
	}
	}
	else {
		cout << "Invallid Choice :(";
	}
	
	return 0;
}