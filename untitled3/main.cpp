#include <iostream>
#include <string>
#include <fstream>

using namespace std;

int main()
{
	cout << "*** PERSONAL DIARY ***" << endl;

	string diaryname = "diary.txt"; //diary file name
	string password = "1605"; //password variable
	string user_input; //user choice
	string user_entry; //user diary entry
	string lines_of_diary; //lines reead from the diary
	string password_input; //user password input

	cout << "Enter your diary password: ";
	cin >> password_input;
	if (password_input != password) {
		cout << "LMAO u thought u could get in huh??" << endl;
		return 0;
	}
	else {
		cout << "Access granted. Welcome to your personal diary!" << endl << endl;
	}

	do {
		cout << "what do you please to do today? write , exit , read , clean or delete? ";
		cin >> user_input;

		if (user_input == "write") {

			cin.ignore(); //clear input buffer

			ofstream diary(diaryname, ios::app);//open file in append mode

			if (!diary.is_open()) {
				cout << "Error opening file!" << endl;
				continue;
			}

			cout << "Type your entry below: " << endl;
			getline(cin, user_entry); // get user entry
			diary << user_entry << endl << endl; //write entry to file
			diary.close();//save and close file
		}

		else if (user_input == "read") {

			ifstream diary("diary.txt"); //file in read mode

			cout << "Your diary entries are: " << lines_of_diary << endl;

			if (!diary.is_open()) {
				cout << "No diary entries yet!" << endl;
				continue;
			} // check if file open

			while (getline(diary, lines_of_diary)) {
				cout << lines_of_diary << endl << endl;
			};

			diary.close(); //close and save file

		}
		else if (user_input == "clean") {

			ofstream diary(diaryname, ios::trunc); //open file in truncate mode

			if (!diary.is_open()) {
				cout << "Error opening file!" << endl << endl;
				continue;
			}//check if file could be opened in cleaning mode

			diary.close(); //close file

			cout << "Diary cleaned!" << endl;

		}
		else if (user_input == "delete") {

			// ensure file is closed before deleting
			if (remove(diaryname.c_str()) != 0) {
				perror("Error deleting file"); // prints reason (requires <cstdio>)
				continue;
			}

			cout << "Diary deleted!" << endl << endl;
		}


	} while (user_input != "exit");


	return 0;
}
