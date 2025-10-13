#include <iostream>
#include <fstream>
//Including iomanip to format the date and time output.
#include <iomanip>
//I had to include limits as I was getting errors using getline and searching it up said I should use cin.ignore to clear the input buffer as like with the pointers it was using random data.
#include <limits>
using namespace std;

//Using a struct to group up a bunch of variables under one name and make it easier to customize and store
struct HighScore {
	//After consulting with people who had already done the project, I was told using a char array would be easier than a string.
	char playerName[20];
	//I chose to use integers for the other variables since I found it easier to put restrictions in place for max-score, date and time.
	int score;
	int hour;
	int minute;
	int day;
	int month;
	int year;
};

//Establish a pointer 
HighScore* highScores = nullptr;
int highScoreCount = 0;

//Function declarations so that I can call them.
void MainMenu();
void SaveNewHighScore();
void SaveAllToFile();
void DisplayHighScores();
void LoadFromFile();
void SortHighScores(HighScore* arr, int low, int high);
int Partition(HighScore* arr, int low, int high);
int FindByName(const char* name);
void swap(int* a, int* b);
void SearchByName(const char* name);

int main() {
	//I learned I can't call this function multiple times, so I call MainMenu() immediately, rather than making any functions in here.
	MainMenu();
	//I was getting some funky results and searching said my pointer might be storing junk data from prior uses or incorrect establishment, so I delete the contents as soon as it's booted.
	//I also make sure to delete any data before using the pointer in any future functions so that this problem hopefully doesn't occur in the future.
	delete[] highScores;
	return 0;
}

//I create a main menu function outside of main() so I can call it multiple times to have a navigateable program, rather than having to restart to do other functions.
void MainMenu() {
	//Gives clear instructions to the user on how to navigate the program.
	cout << "Please enter the digit of which function you would like to perform: \n1. Save New High Score\n2. Load High Scores\n3. Search By High Scores Name\n4. Exit Program\n";
	//I have to create a variable to store the user's choice. I tried int and char but an integer caused the program to crash if the user inputted a letter or if I entered multiple incorrect integers.
	//With char, it would call the else statement for each character in the input, so typing "egg" called the else statement three times.
	string choice;
	cin >> choice;
	//If the user types one, LoadHighScores() is called, two, SaveNewHighScore() is called, three search by name and four the program stops. If the user types anything else, an error message is displayed and MainMenu() is called again.
	if (choice == "1") {
		SaveNewHighScore();
	}
	else if (choice == "2") {
		DisplayHighScores();
	}
	else if (choice == "3") {
		SearchByName(nullptr);
	}
	else if (choice == "4") {
		cout << "Exiting program\n";
		return;
	}
	else {
		cout << "Invalid number selected. Try again.\n";
		MainMenu();
	}
}

//This function appends a new high score to the file.
void SaveNewHighScore() {
	//Load from file to make sure that the existing high score file is loaded and not overwritten.
	LoadFromFile();
	//Create a temporary HighScore to stor the player's input.
	HighScore newHighScore;
	//Get user name.
	cout << "Enter your name: ";
	//Using cin caused a massive error when using names with spaces, crashing the entire program. I switched to cin.getline to read the entire line instead.
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	cin.getline(newHighScore.playerName, 20);
	//I chose 20 characters as it allows longer names/usernames and for people with common names they can customize it so 2 James don't overwrite each other's scores. It also keeps file size down but who cares about that lmao.
	if (strlen(newHighScore.playerName) > 20) {
		cout << "Name too long. Please use 20 characters or less.\n";
		SaveNewHighScore();
		return;
	}
	//I realised I forgot to check if no input was entered.
	else if (strlen(newHighScore.playerName) == 0) {
		cout << "Name cannot be blank.\n";
		SaveNewHighScore();
		return;
	}
	//I set the score limit to 999,999,999 because most arcade games that I've seen (which are usually the most common use cases for a high score system) were usually limited to 9 digits.
	//I also check to make sure someone hasn't entered a negative number or zero.
	cout << "Enter your score: ";
	cin >> newHighScore.score;
	//Jaxon found that I had completely forgotten to check if non-numbers were entered, and crashed the program in 3 seconds after asked him to look over it, so I added this while loop to check if letters are entered.
	while (!(cin >> newHighScore.score)) {
		cout << "Invalid input. Please enter a valid number: ";
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
	}
	if (newHighScore.score <= 0 || newHighScore.score > 999999999) {
		cout << "Score must be a number above 0 but below 1 million.\n";
		MainMenu();
		return;
	}
	//I experimented using #include <ctime> to get the local time, but I kept getting error messages saying it was unsafe and the only solution I saw was to include #pragma warning(disable : 4996) 
	// I felt this solution didn't conform to the instruction "Your completed program must compile without errors or warnings", so I instead opted to just have the user input the date and time manually and format it instead.
	cout << "Enter the hour you achieved this score (00-23): ";
	cin >> newHighScore.hour;
	while (!(cin >> newHighScore.hour)) {
		cout << "Invalid input. Please enter a valid number: ";
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
	}
	if (newHighScore.hour < 0 || newHighScore.hour > 23) {
		cout << "Hour must be between 00 and 23.\n";
		MainMenu();
		return;
	}
	cout << "Enter the minute you achieved this score (00-59): ";
	cin >> newHighScore.minute;
	while (!(cin >> newHighScore.minute)) {
		cout << "Invalid input. Please enter a valid number: ";
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
	}
	if (newHighScore.minute < 0 || newHighScore.minute > 59) {
		cout << "Minute must be between 00 and 59.\n";
		MainMenu();
		return;
	}
	cout << "Enter the day you achieved this score (01-31): ";
	cin >> newHighScore.day;
	while (!(cin >> newHighScore.day)) {
		cout << "Invalid input. Please enter a valid number: ";
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
	}
	if (newHighScore.day < 1 || newHighScore.day > 31) {
		cout << "Day must be between 01 and 31.\n";
		MainMenu();
		return;
	}
	cout << "Enter the month you achieved this score (01-12): ";
	cin >> newHighScore.month;
	while (!(cin >> newHighScore.month)) {
		cout << "Invalid input. Please enter a valid number: ";
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
	}
	if (newHighScore.month < 1 || newHighScore.month > 12) {
		cout << "Month must be between 01 and 12.\n";
		MainMenu();
		return;
	}
	cout << "Enter the year you achieved this score (YYYY): ";
	cin >> newHighScore.year;
	while (!(cin >> newHighScore.year)) {
		cout << "Invalid input. Please enter a valid number: ";
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
	}
	if (newHighScore.year < 1000 || newHighScore.year > 9999) {
		cout << "Year must be a positive 4 digit number.\n";
		MainMenu();
		return;
	}
	//This checks to see if the player name entered matches any in the file.
	int idx = FindByName(newHighScore.playerName);
	//If the username exists
	if (idx != -1) {
		//If the new score is more than the old score, we save the new high score info.
		if (newHighScore.score > highScores[idx].score) {
			highScores[idx] = newHighScore;
			cout << "New high score for " << newHighScore.playerName << " saved!\n";
		}
		//If the new score is lower it isn't saved.
		else {
			cout << "Existing score for " << newHighScore.playerName << " is higher. New score not saved.\n";
		}
	}
	//If the username doesn't exist, then it adds the score to the file.
	else {
		HighScore* temp = new HighScore[highScoreCount + 1];
		for (int i = 0; i < highScoreCount; ++i) {
			temp[i] = highScores[i];
		}
		temp[highScoreCount] = newHighScore;
		delete[] highScores;
		highScores = temp;
		highScoreCount++;
		cout << "High score for new player " << newHighScore.playerName << " saved!\n";
	}
	//Sort all the highscores and save the files.
	SortHighScores(highScores, 0, highScoreCount - 1);
	SaveAllToFile();
	cout << "High scores saved successfully!\nEnter any key to return to the main menu.\n";
	//So I searched how to detect if the user presses a key so I could create a "press any key to continue" function but it looks to be platform dependant and I don't want to get marked down if a marker tries to use linux, so everyone must suffer.
	char exitChar;
	cin >> exitChar;
	MainMenu();
	return;
}

void DisplayHighScores() {
	//"To display the scores from the file, you must first load the file" - Sun Tzu, The art of war.
	LoadFromFile();
	//Checks to see if there are no high scores in the file
	if (highScoreCount == 0) {
		cout << "No high scores to display.\n";
		cout << "Enter any key to return to the main menu.\n";
		char exitChar;
		cin >> exitChar;
		MainMenu();
		return;
	}
	//Sorts the high scores, just in case they have not been sorted properly beforehand (like if someone imports a custom file)
	SortHighScores(highScores, 0, highScoreCount - 1);
	//Creates the variable we will use to contain the file contents
	HighScore loadedHighScore;
	//Opens the file
	ifstream fin("highscores.dat", ios::in | ios::binary);
	//If the file is loaded correctly with no errors we read the data into loadedHighScore and then display them. 
	if (fin.good()) {
		while (!fin.eof() && fin.peek() != EOF) {
			//Using setw and setfill to ensure two digit formatting for hours, minutes, days, and months to make everything uniform regardless whether the user entered one or two digits.
			fin.read((char*)&loadedHighScore, sizeof(HighScore));
			cout << loadedHighScore.playerName << " - " << loadedHighScore.score << " - " 
			<< setw(2) << setfill('0') << loadedHighScore.hour << ":"
			<< setw(2) << setfill('0') << loadedHighScore.minute << " "
			<< setw(2) << setfill('0') << loadedHighScore.day << "/"
			<< setw(2) << setfill('0') << loadedHighScore.month << "/"
			<< loadedHighScore.year << "\n";
		}
	}
	//This is in case the file doesn't exist or cannot be read due to errors
	else if (!fin) {
		cout << "No high score file found.\n";
		highScoreCount = 0;
	}
	cout << "Enter any key to return to the main menu.\n";
	char exitChar;
	cin >> exitChar;
	MainMenu();
	return;
}

void LoadFromFile() {
	//Same opening file and checking that the file exists/can be read
	ifstream fin("highscores.dat", ios::in | ios::binary);
	if (!fin) {
		return;
	}
	//Creates a pointer at the end of the file
	fin.seekg(0, ios::end);
	//Gets the position via file size in bytes and turns it into an integer
	streamoff fileSize = fin.tellg();
	//This calculates how many HighScores are in the file by dividing it
	highScoreCount = static_cast<int>(fileSize / sizeof(HighScore));
	//This resets to the start to read the contents
	fin.seekg(0, ios::beg);
	//Deletes any pre-exisitng data in the array
	delete[] highScores;
	//Assigns all the data to highScores as an array of the HighScore type.
	highScores = new HighScore[highScoreCount];
	//fin.read helps prevent corrupted or incompatible data being written to highScores
	fin.read((char*)highScores, fileSize);
	fin.close();
}

void SortHighScores(HighScore* array, int low, int high) {
	//If the high score count is 0 or 1 it doesn't need to be sorted.
	if (highScoreCount <= 1) return;
	//I was using bubble sort to get basic functionality to see if the changes were being saved 
	//for (int i = 0; i < highScoreCount - 1; ++i) {
	//	for (int j = 0; j < highScoreCount - i - 1; ++j) {
	//		if (highScores[j].score < highScores[j + 1].score) {
	//			HighScore temp = highScores[j];
	//			highScores[j] = highScores[j + 1];
	//			highScores[j + 1] = temp;
	//		}
	//	}
	//}

	//I 100% just searched quick sort tutorial and followed most of what programiz.com/dsa/quick-sort said to do.
	if (low < high) {
		//finds the pivot element
		int pi = Partition(array, low, high);
		SortHighScores(array, low, pi - 1);
		SortHighScores(array, pi + 1, high);
	}
	//Removed the ofstream and file write from the tutorial and used my function I already made.
	SaveAllToFile();
}

int Partition(HighScore* array, int low, int high) {
	int pivot = array[high].score;
	int i = low - 1;

	for (int j = low; j < high; j++) {
		//Changed this from <= in the guide, to > because it was sorting lowest to highest rather than highest to lowest.
		if (array[j].score > pivot) {
			i++;
			//Also removed the ampersands because it was causing errors.
			swap(array[i], array[j]);
		}
	}
	swap(array[i + 1], array[high]);
	return (i + 1);
}
//Rather than write out temp = a and a = b and b = t every time it was used, they just made a function for it which is very smart and I should do this in the future when I make code where I do one thing nine thousand times.
void swap(int* a, int* b) {
	int t = *a;
	*a = *b;
	*b = t;
}
//This checks to see if the name entered by a user matches an existing name in the file and returns the index if it does, or -1 if it doesn't.
int FindByName(const char* name) {
	for (int i = 0; i < highScoreCount; ++i) {
		if (strcmp(highScores[i].playerName, name) == 0) {
			return i;
		}
	}
	return -1;
}
//This saves all the high scores to the file.
void SaveAllToFile() {
	ofstream fout("highscores.dat", ios::out | ios::binary);
	if (fout.good()) {
		fout.write((char*)highScores, highScoreCount * sizeof(HighScore));
		fout.close();
	}
	else {
		cout << "Error writing scores to file.\n";
	}
}
//I totally didn't forget this was part of the requirements and had to add it Monday morning. 
void SearchByName(const char* name) {
	LoadFromFile();
	HighScore searchHighScore;
	cout << "Enter name to search for: ";
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	cin.getline(searchHighScore.playerName, 20);
	int idx = FindByName(searchHighScore.playerName);
	if (idx != -1) {
		searchHighScore = highScores[idx];
		cout << searchHighScore.playerName << " - " << searchHighScore.score << " - "
			<< setw(2) << setfill('0') << searchHighScore.hour << ":"
			<< setw(2) << setfill('0') << searchHighScore.minute << " "
			<< setw(2) << setfill('0') << searchHighScore.day << "/"
			<< setw(2) << setfill('0') << searchHighScore.month << "/"
			<< searchHighScore.year << "\n";
	}
	else {
		cout << "No high score found for player " << searchHighScore.playerName << ".\n";
	}
	cout << "Enter 1 to search again, or any other key to return to the main menu.\n";
	char exitChar;
	cin >> exitChar;
	if (exitChar == '1') {
		SearchByName(nullptr);
		return;
	}
	else {
		MainMenu();
		return;
	}
}