#pragma once
#include <iostream>
#include <string>

enum Difficulty
{
	Easy,
	Medium,
	Hard
};

struct userData
{
	int score = 0;
	int bestScore = 0;
};

struct userSettings 
{
	int volume = 100;
	bool darkMode = false;
};

// Other functions
void cls(); // Clears screen
void errorMsg(const std::string& msg); // Error message

// Menu's
void howToPlayMenu(); // How to play menu
void difficultyMenu(Difficulty& currentDifficulty); // Difficulty menu
void settingsMenu(userSettings& setting); // Settings menu

// User data
void parseFileUserData(userData& data, const std::string& line); // Parses user data file
void saveUserData(userData& data); // Saves user data
void loadUserData(userData& data); // Loads user data

// Settings
void parseFileUserSettings(userSettings& setting, const std::string& line); // Parses user settings file
void saveUserSettings(userSettings& setting); // Saves user settings
void loadUserSettings(userSettings& setting); // Loads user settings