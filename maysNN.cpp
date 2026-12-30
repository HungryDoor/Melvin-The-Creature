#include "maysNN.h"

#include <iostream>
#include <cmath>
#include <ctime>
#include <fstream>
#include <queue>
#include <vector>

using namespace std;


//storing number of inputs and hidden layers
int inpNum = 5;
int hideLA = 10;

int maysNN::setLayers(int setInputNum, int setHideNum){
	inpNum = setInputNum;
	hideLA = setHideNum;
	return 1;
}

int maysNN::toUse(double largestAscii){
	//declare places to store info
	double daInputs[inpNum];
	
	//various variables
	double dotSumZ;
	
	//weight arrays
	double weightsOne[hideLA][inpNum];
	double weightsTwo[hideLA];
	
	//bias array/var
	double biasOne[hideLA];
	double biasTwo = 0.0;
	
	//output array/vars
	double aOne[hideLA];
	double aTwo;
	
	//loading weights
	ifstream weightFile;
	weightFile.open("daWeights.txt");
	for (int c = 0; c < hideLA; c++){
		for (int d = 0; d < inpNum; d++){
			weightFile >> weightsOne[c][d];
		}
		weightFile >> weightsTwo[c];
	}
	
	for (int e = 0; e < hideLA; e++){
		weightFile >> biasOne[e];
	}
	
	weightFile >> biasTwo;
	
	//obtain input vars
	ifstream whatsMelThinkin;
	whatsMelThinkin.open("Melvin'sThoughts.txt");
	for (int p = 0; p < inpNum; p++){
		whatsMelThinkin >> daInputs[p];
		daInputs[p] = daInputs[p] / largestAscii;
	}
	
	//forward pass
	//multiply W1 matrix by x
	//add bias1 and calculate a1
	for (int t = 0; t < hideLA; t++){
		
		dotSumZ = 0;
		
		for (int r = 0; r < inpNum; r++){
			dotSumZ += weightsOne[t][r] * daInputs[r];
		}
		
		dotSumZ += biasOne[t];
		
		//activation function
		aOne[t] = 1.0 / (1.0 + exp(-1.0 * dotSumZ));
	}
	
	//multiply W2 matrix by a1
	//add bias2 and calculate a2
	dotSumZ = 0;
	for (int f = 0; f < hideLA; f++){
		dotSumZ += weightsTwo[f] * aOne[f];
	}
	
	dotSumZ += biasTwo;
	
	aTwo = 1.0 / (1.0 + exp(-1.0 * dotSumZ));
	
	//cout << endl << aTwo << "\nWhen rounded: " << round(aTwo) << endl;
	return round(largestAscii * aTwo);
}








int maysNN::toTrain(double largestAscii){
	
	// -- declaring variables --
	
	//place for inputs
	double daInputs[inpNum];
	
	//weight arrays
	double weightsOne[hideLA][inpNum];
	double weightsTwo[hideLA];
	
	//bias array/var
	double biasOne[hideLA];
	double biasTwo = 0.0;
	
	//output array/vars
	double aOne[hideLA];
	double aTwo;
	
	//various variables
	double dotSumZ;
	double daLoss = 1.0;
	double sumAssist;
	double sumBassist;
	int randomizeNeg;
	int trainingComplete = 0;
	double melHelp = 0;
	
	//ascii values of read in text
	queue<double> melAscii;
	
	//variables used in backpropigation
	double sigmoidOne[hideLA];
	double sigmoidTwo = 0.0;
	double weightPrimeOne[hideLA][inpNum];
	double weightPrimeTwo[hideLA];
	double aPrimeOne[hideLA];
	double learningRate = 0.01;
	
	//set values based upon hiddenLayer number
	for (int e = 0; e < hideLA; e++){
		biasOne[e] = 0.0;
		sigmoidOne[e] = 0.0;
		weightPrimeTwo[e] = 0.0;
		
		for (int r = 0; r < inpNum; r++){
			weightPrimeOne[e][r] = 0.0;
		}
		
	}
	
	//prepare to read in ascii values
	ifstream melTho;
	melTho.open("Melvin'sThoughts.txt");
	
	//read them in
	while(melTho >> melHelp){
		melHelp = melHelp / largestAscii;
		melAscii.push(melHelp);
	}
	
	//cout << melAscii.size() << endl;
	
	//array containing target input-output data
	int testNumb = static_cast<int>(melAscii.size()) - inpNum;
	double doubNumb = static_cast<double>(testNumb);
	//double inOutData[testNumb][inpNum + 1];
	vector<vector<double>> inOutData(testNumb, vector<double>(inpNum + 1, 0.0));

	//set correct cases
	int melPosX = 0;
	int melPosY = 0;
	int melCount = 0;
	while (melAscii.size() > 0){
		melHelp = melAscii.front();
		melAscii.pop();
		
		//fill correct answers diagonally
		while (melPosY >= 0 && melPosX <= inpNum){
			//protect against missing the array
			if (melPosY < testNumb){
				inOutData[melPosY][melPosX] = melHelp;
			}
			melPosY--;
			melPosX++;
		}
		
		melCount++;
		melPosY = melCount;
		melPosX = 0;
	}
	
	//output file
	ofstream weightFile("daWeights.txt");
	
	//set random seed based on time
	srand((unsigned int)(time(nullptr)));
	
	//set random weight values
	for (int x = 0; x < hideLA; x++){
		
		//use randomizeNeg as negative randomizer
		randomizeNeg = pow(-1.0, (rand() % 2));
		
		//make random weights with magnitude < 1
		for (int y = 0; y < inpNum; y++){
			weightsOne[x][y] = double((rand() % 10) / 10.0 * randomizeNeg);
		}
		weightsTwo[x] = double(rand() % 3);
	}
	
	
	//start looping procedure
	for (int epocs = 0; epocs < 30000; epocs++){
		if(epocs % 100 == 0){
			cout << "Epoch: " << epocs << endl;
		}
		for (int inOutChoice = 0; inOutChoice < testNumb; inOutChoice++){
			
			//select random input-output data
			for (int i = 0; i < inpNum; i++){
				daInputs[i] = inOutData[inOutChoice][i];
			}
			
			
			//forward pass
			//multiply W1 matrix by x
			//add bias1 and calculate a1
			for (int t = 0; t < hideLA; t++){
				
				dotSumZ = 0;
				
				for (int r = 0; r < inpNum; r++){
					dotSumZ += weightsOne[t][r] * daInputs[r];
				}
				
				dotSumZ += biasOne[t];
				
				//activation function
				aOne[t] = 1.0 / (1.0 + exp(-1.0 * dotSumZ));
			}
			
			//multiply W2 matrix by a1
			//add bias2 and calculate a2
			dotSumZ = 0;
			for (int f = 0; f < hideLA; f++){
				dotSumZ += weightsTwo[f] * aOne[f];
			}
			
			dotSumZ += biasTwo;
			
			aTwo = 1.0 / (1.0 + exp(-1.0 * dotSumZ));
			
			//measure loss
			daLoss = (inOutData[inOutChoice][inpNum] - aTwo) * (inOutData[inOutChoice][inpNum] - aTwo) / 2.0; //2 based on output # + 1
			
			/*
			if (0.05 > daLoss){
				trainingComplete = 1;
				cout << "Training Complete in " << epocs << " epocs.\nLoss is now " << daLoss << ".\n";
				break;
			}
			*/
			//backpropigation
			
			sumAssist = (aTwo - inOutData[inOutChoice][inpNum]) * aTwo * (1.0 - aTwo);
			sigmoidTwo += sumAssist;
			
			for (int k = 0; k < hideLA; k++){
				weightPrimeTwo[k] += sumAssist * aOne[k];
				
				aPrimeOne[k] = sumAssist * weightsTwo[k];
				
				sumBassist = aPrimeOne[k] * aOne[k] * (1.0 - aOne[k]);
				sigmoidOne[k] += sumBassist;
				
				for (int u = 0; u < inpNum; u++){
					weightPrimeOne[k][u] += sumBassist * inOutData[inOutChoice][u];
				}
			}
			
		}
		
		if (trainingComplete == 1){
			break;
		}
		
		//update weights (gradient descent)
		for (int j = 0; j < hideLA; j++){
			for (int q = 0; q < inpNum; q++){
				weightsOne[j][q] -= (learningRate * weightPrimeOne[j][q] / doubNumb);
				weightPrimeOne[j][q] = 0.0;
			}
			weightsTwo[j] -= (learningRate * weightPrimeTwo[j] / doubNumb);
			weightPrimeTwo[j] = 0.0;
			
			biasOne[j] -= (learningRate * sigmoidOne[j] / doubNumb);
			sigmoidOne[j] = 0.0;
		}
		
		biasTwo -= (learningRate * sigmoidTwo / doubNumb);
		sigmoidTwo = 0.0;
		
	}
	
	//once done calculating weights, output to file
	for (int j = 0; j < hideLA; j++){
		for (int h = 0; h < inpNum; h++){
				weightFile << weightsOne[j][h] << " ";
		}
		weightFile << weightsTwo[j] << " \n";
	}
	
	for (int u = 0; u < hideLA; u++){
		weightFile << biasOne[u] << " ";
	}
	
	weightFile << biasTwo << " \n";
	
	return 1;
}
