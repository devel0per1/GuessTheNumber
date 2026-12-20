#include <iostream>
#include <string>
#include <thread>
#include <chrono>
#include <random>
#include <limits>
#include <vector>
#include "Functions.h"

// MAIN

int main() {

	// Start of number generation

	std::random_device rd; // Set the first number combination
	std::mt19937 gen(rd()); // Add to number combination

	int maxNumber = 6; // By default init to 6

	std::string choice;
	int menuChoice;
	std::vector<std::string> difficulty = {"Easy", "Medium", "Hard"}; // Easy = 1 to 6 // Medium 1 to 10 // Hard 1 to 20
	Difficulty currentDifficulty = Easy;
	std::vector<int> maxNumbers = { 6, 10, 20 };
	userData data;
	userSettings setting;
	constexpr int ATTEMPTS = 3;
	int attemptCounter = 0;
	
	loadUserData(data); // Load data (USER)

	while (true) {

		maxNumber = maxNumbers[currentDifficulty];
		std::uniform_int_distribution<int> dice(1, maxNumber); // Generate numbers from 1 to maxNumber

		choice.clear(); // Update choice because the 'Play' button is not executable, otherwise choice will always equal "n" and second while loop will not start

		std::cout << "<<< Guess the number >>>\n";
		std::cout << "Best score: " << data.bestScore << '\n';
		std::cout << '\n';
		std::cout << "1. Play\n";
		std::cout << "2. Difficulty: " << difficulty[currentDifficulty] << '\n';
		std::cout << "3. How to play?\n";
		std::cout << "4. Settings\n";
		std::cout << "5. Exit\n";
		std::cin >> menuChoice;
		
		if (std::cin.fail()) {

			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			errorMsg("Invalid input.");
			continue;
		}
		else if (menuChoice == 1) { // Choice 1 Play

			cls();

			while (true) { // Game loop

				if (choice == "n") {

					break;
				}

				choice.clear();
				std::cout << "Rolling a dice";

				for (int i = 0; i < 3; i++) {

					std::cout << ".";
					std::this_thread::sleep_for(std::chrono::milliseconds(300));
				}

				int randomNumber = dice(gen);
				std::string input;
				cls();

				while (true) {

					if (choice == "n") {
					
						cls();
						break;
					}
					else if (choice == "y") {

						cls();
						break;
					}

					choice.clear();

					std::cout << "Guess the number (from 1 to " << maxNumber << "): ";
					std::cin >> input;

					try {

						int number = stoi(input);

						if (number < 1 || number > maxNumber) {

							std::cout << "Enter a number between 1 and " << maxNumber << '.\n';
							system("pause");
							cls();
							continue;
						}
						else if (number != randomNumber) { // If number is not guessed

							cls();

							attemptCounter++;

							std::cout << "Wrong, try again.\n";
							if (number < randomNumber) {

								std::cout << "[Hint]: Your number is smaller than guessed number.\n";
							}
							else if (number > randomNumber) {

								std::cout << "[Hint]: Your number is greater than guessed number.\n";
							}
							std::cout << "Attempts left: " << ATTEMPTS - attemptCounter << '\n';

							if (attemptCounter == ATTEMPTS) {

								cls();
								attemptCounter = 0;

								while (true) {

									std::cout << "Game over!" << '\n';
									std::cout << "The guessed number was: " << randomNumber << '\n';
									std::cout << "Score: " << data.score << '\n';
									std::cout << '\n';
									std::cout << "Continue? (y/n): \n";
									std::cin >> choice;

									cls();

									if (choice == "y") {

										saveUserData(data); // Save data (USER)
										break;
									}
									else if (choice == "n") {

										saveUserData(data); // Save data (USER)
										break;
									}
									else {

										errorMsg("Invalid choice/input.");
										continue;
									}
								}
							}
						}
						else if (number == randomNumber) { // If guessed

							data.score++;
							attemptCounter++;

							cls();

							while (true) {

								std::cout << "<<< You guessed it! >>>\n";
								std::cout << "The chosen number is " << randomNumber << '\n';
								std::cout << "Score: " << data.score << '\n';
								std::cout << "Attempts used: " << attemptCounter << '\n';

								attemptCounter = 0; // Update attemptCounter

								if (data.score > data.bestScore) { // Update bestScore

									data.bestScore = data.score;
									saveUserData(data); // Save data (USER)
								}

								std::cout << "\nContinue? (y/n)\n";
								std::cin >> choice;

								cls();

								if (choice == "y") {

									saveUserData(data); // Save data (USER)
									break; // Exit this loop
								}
								else if (choice == "n") {

									saveUserData(data); // Save data (USER)
									break; // Exit this loop and check the choice value again at the beginning of the game loop
								}
								else {

									errorMsg("Invalid choice/input.");
								}
							} // while
						} // If guessed (else if)
					} // try 
					catch (const std::exception& e) {

						std::cout << '\n' << e.what() << '\n';
						system("pause");
						cls();
					} // catch
				}    // while Guess/input a number
			}		// while Game loop
		}		   // End Choice 1

		else if (menuChoice == 2) { // Choice 2 Difficulty
		
			difficultyMenu(currentDifficulty);
		} // End Choice 2
		else if (menuChoice == 3) { // Choice 3 How to play

			howToPlayMenu();
		} // End Choice 3
		else  if (menuChoice == 4) { // Choice 4 Settings

			loadUserSettings(setting); // Load settings (USER)
			settingsMenu(setting);
		} // End Choice 4
		else if (menuChoice == 5) { // Choice 5 Exit

			saveUserData(data); // Save data (USER)
			cls();
			return 0;
		} // End Choice 5
		else {

			errorMsg("Invalid choice.");
		}
	}	return 0;
}