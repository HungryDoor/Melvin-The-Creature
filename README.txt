Name: Noah Mays
Project: Final Exam Project: SLM Any % From Scratch
Date Started  : 12/02/2026
Date Finished : 12/07/2026

Details: This was my attempt to see how far into making
	 a Small Language Model (SML) I could get, without
	 using PyTorch, downloading weights, or using pre-
	 written code from any source other than myself
	 (Json files were the only exception for organization).

	 While not completely functional, I managed to
	 merge the first and second assignments, the BPE
	 Tokenizer and the basic Neural Net, and made a
	 program that responds based on user input.


-----RUNNING THE PROGRAM-----

1) Open a command line window inside the directory this file is in.

2) Run the following command:
g++ maysFinalDriver.cpp maysNN.cpp nmbpeTokenizer.cpp -Ijson-develop/include -o melvinTime

3) Then, use the following command:
melvinTime

4) The progam should walk you through how to use it. However,
	the Train function is not completely customizable as the
	last input, the 1 to 20 scale, must be 5 to work for now.

	When talking to Melvin, he currently only listens to the
	first 4-5 words (tokens) that are input. Words/tokens after
	that are ignored and will not change the output.

-----EPOCH TRAINING COUNTS-----

Epochs: 30000
	-Going through every 5 token combination in alice_in_wonderland.txt
	 and finding the loss for each per epoch.

Text: alice_in_wonderland.txt


