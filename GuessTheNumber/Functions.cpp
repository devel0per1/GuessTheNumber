#include "Functions.h"
#include <iostream>
#include <string>
#include <fstream>

void cls() { // Clears the screen

	system("cls");
}

void errorMsg(const std::string& msg) { // Error message 

	cls();
	std::cout << "[Error]: " << msg << '\n';
	system("pause");
	cls();
}

void howToPlayMenu() { // How to play Menu

	cls();

	std::cout << "=== HOW TO PLAY ===\n\n";

	std::cout << "--- Guess the secret number ---\n\n";

	std::cout << "To get started, choose option '1' from the main menu.\n\n";

	std::cout << "--- Difficulty ---\n";
	std::cout << "There are three difficulty modes:\n\n";

	std::cout << "1. Easy: The number range is from 1 to 6.\n";
	std::cout << "2. Medium: The number range is from 1 to 10.\n";
	std::cout << "3. Hard: The number range is from 1 to 20.\n\n";

	std::cout << "Good luck!\n\n";

	system("pause");
	cls();
}

void difficultyMenu(Difficulty& currentDifficulty) {

	cls();

	std::string difficulty;

	int changeDifficulty;

	while (true) {

		if (currentDifficulty == Easy) {

			difficulty = "Easy";
		}
		else if (currentDifficulty == Medium) {

			difficulty = "Medium";
		}
		else if (currentDifficulty == Hard) {

			difficulty = "Hard";
		}

		std::cout << "--- Select difficulty ---\n\n";
		std::cout << "Current difficulty: " << difficulty << '\n';
		std::cout << "\n1. Easy (from 1 to 6)\n";
		std::cout << "2. Medium (from 1 to 10)\n";
		std::cout << "3. Hard (from 1 to 20)\n";
		std::cout << "\nType '0' to exit.\n";
		std::cin >> changeDifficulty;

		if (std::cin.fail()) {

			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			errorMsg("Invalid input.");
			continue;
		}
		else if (changeDifficulty == 0) {

			cls();
			return;
		}
		
		switch (changeDifficulty) {

		case 1:

			currentDifficulty = Easy;
			cls();
			break;

		case 2:

			currentDifficulty = Medium;
			cls();
			break;

		case 3:

			currentDifficulty = Hard;
			cls();
			break;

		default:

			errorMsg("Invalid option.");
			break;
		}
	}
}

void parseFileUserData(userData& data, const std::string& line) {

	size_t pos = line.find('=');

	if (pos == std::string::npos) {

		errorMsg("Symbol not found.");
		return;
	}

	std::string key = line.substr(0, pos);
	std::string value = line.substr(pos + 1);

	try {

		if (key == "score") {

			data.score = stoi(value);
		}
		else if (key == "bestScore") {

			data.bestScore = stoi(value);
		}
	}
	catch (const std::exception& e) {

		cls();
		std::cout << "[Exception occurred] ";
		std::cout << e.what() << '\n';
		system("pause");
		cls();
		return;
	}
}

void saveUserData(userData& data) {

	std::ofstream file("UserData.txt");

	if (!file) {

		errorMsg("The file 'UserData.txt' was not found.");
		return;
	}

	file << "score=" << data.score << '\n';
	file << "bestScore=" << data.bestScore << '\n';
}

void loadUserData(userData& data) {

	std::ifstream file("UserData.txt");

	if (!file) {
		
		errorMsg("The file 'UserData.txt' is corrupted.");
	}

	std::string line;

	while (std::getline(file, line)) {

		parseFileUserData(data, line);
	}
}

void parseFileUserSettings(userSettings& setting, const std::string& line) {

	size_t pos = line.find('=');

	if (pos == std::string::npos) {

		errorMsg("Symbol not found.");
		return;
	}

	std::string key = line.substr(0, pos);
	std::string value = line.substr(pos + 1);

	try {

		if (key == "volume") {
			
			setting.volume = stoi(value);
		}
		else if (key == "darkMode") {

			setting.darkMode = stoi(value) != 0;
		}
	}
	catch (const std::exception& e) {

		cls();
		std::cout << "[Exception occurred] ";
		std::cout << e.what() << '\n';
		system("pause");
		cls();
		return;
	}
}

void saveUserSettings(userSettings& setting) {

	std::ofstream file("UserSettings.txt");

	if (!file) {

		errorMsg("The file 'UserSettings.txt' was not found.");
		return;
	}

	file << "volume=" << setting.volume << '\n';
	file << "darkMode=" << setting.darkMode << '\n';
}

void loadUserSettings(userSettings& setting) {

	std::ifstream file("UserSettings.txt");

	if (!file) {

		errorMsg("The file 'UserSettings.txt' is corrupted.");
		return;
	}

	std::string line;

	while (std::getline(file, line)) {

		parseFileUserSettings(setting, line);
	}
}

void settingsChangedMsg() {

	cls();
	std::cout << "Settings changed.\n";
}

void settingsMenu(userSettings& setting) {

	cls();

	int settingsChoice;

	while (true) {

		std::cout << "--- Settings ---\n";
		std::cout << "1. Volume: " << setting.volume << '\n';
		std::cout << "2. Dark Mode: " << (setting.darkMode ? "ON" : "OFF") << '\n';
		std::cout << "3. Exit" << '\n';
		std::cin >> settingsChoice;

		if (std::cin.fail()) {

			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			errorMsg("Invalid input.");
			continue;
		}
		else if (settingsChoice == 3) {

			saveUserSettings(setting);
			cls();
			break;
		}
		else if (settingsChoice == 1) {

			cls();

			std::string inputVolume;

			while (true) {

				std::cout << "Enter a value for volume (type 'q' to exit): ";
				std::cin >> inputVolume;

				if (inputVolume == "q") {

					cls();
					break;
				}
				try {

					int newVolume = stoi(inputVolume);

					if (newVolume < 0 || newVolume > 100) {

						errorMsg("The volume range should be from 0 to 100.");
						continue;
					}

					setting.volume = newVolume;
					saveUserSettings(setting);
					settingsChangedMsg();
					break;
				}
				catch (const std::exception&) {

					errorMsg("Invalid input.");
				}
			}
		}
		else if (settingsChoice == 2) {

			setting.darkMode = !setting.darkMode;
			saveUserSettings(setting);
			settingsChangedMsg();
		}
		else {

			errorMsg("Invalid option.");
		}
	}
}
