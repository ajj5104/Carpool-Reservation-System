/************************************************/
/* Title: main.cpp								*/
/* Developer: Anthony Jayson					*/
/* Description: Contains the basic steps that	*/
/* make the program run. Holds it all together. */
/************************************************/
#include "classes/Reservation.h"
#include "classes/Vehicle.h"
#include "classes/Compact.h"
#include "classes/Pickup.h"
#include "classes/Sedan.h"
#include "classes/Player.h"
#include "classes/Menu.h"
#include "functions/carpool.h"
#include <fstream>
#include <map>
#include <vector>
#include <iostream>

const std::string systemAdminPassword = "1234";     // The password required to access system admin commands



int main(void) {
	std::map<int, Reservation> reservationList;	// A map that contains all of the active reservations
	std::ifstream teamLoad;	// In stream that is used to load the team members and credits

	/* Initializes the different vehicles and puts them into a map */
	std::map<Vehicle_Identifiers, Pickup> allPickups;
	std::map<Vehicle_Identifiers, Compact> allCompacts;
	std::map<Vehicle_Identifiers, Sedan> allSedans;

	Pickup car00;	// Default Pickup
	Compact car01;	// Default Compact
	Sedan car02;	// Default Sedan

	allPickups[PURPLE_PICKUP] = car00;
	allPickups[GREEN_PICKUP] = car00;
	allPickups[BLACK_PICKUP] = car00;
	allCompacts[RED_COMPACT] = car01;
	allCompacts[BLUE_COMPACT] = car01;
	allCompacts[YELLOW_COMPACT] = car01;
	allSedans[BLUE_SEDAN] = car02;
	allSedans[BLACK_SEDAN] = car02;
	allSedans[GREEN_SEDAN] = car02;

	/* Opens file and loads team into a vector of players and sets the first 9 members to be drivers */
	std::string firstNameTemp;
	std::string lastNameTemp;
	int creditsTemp;
	std::vector<Player> team;

	teamLoad.open("dodgeball_team.txt");
	while (!teamLoad.eof()) {
		teamLoad >> firstNameTemp;
		teamLoad >> lastNameTemp;
		teamLoad >> creditsTemp;

		firstNameTemp.append(" ");
		firstNameTemp.append(lastNameTemp);

		if (creditsTemp == -1) { creditsTemp = -1; }
		
		Player tempPlayer(firstNameTemp, creditsTemp);
		team.push_back(tempPlayer);
	}
	teamLoad.close();

	/* Display Menu and Ask User for Input */
	Menu menu01;	// The menu object
	std::string userMenuSelection;
	bool quitMenu = false;

	do {
		system("cls");

		menu01.PrintMenu();
		std::cin >> userMenuSelection;
		printf("\n");

		/* Sends program where it belongs based on selection */
		if (userMenuSelection == "create") {
			Reservation newRes(team, allPickups, allCompacts, allSedans);
			int tempPIN = newRes.ReturnPIN();
			reservationList[tempPIN] = newRes;
			printf("Reservation PIN Number: %i\n", tempPIN);

			system("pause");
		}
		else if (userMenuSelection == "modify") {
			system("cls");

			bool validAns = false;
			do {
				int tempPIN;
				printf("Please enter your PIN number: ");
				std::cin >> tempPIN;
				printf("\n");

				if (tempPIN = reservationList[tempPIN].ReturnPIN()) {	// PINs match
					std::string nameFirst;
					std::string nameLast;
					std::string name;
					printf("Valid PIN. Please enter your full name:	");
					std::cin >> nameFirst >> nameLast;
					name.append(nameFirst);
					name.append(" ");
					name.append(nameLast);
					printf("\n");

					if (name == reservationList[tempPIN].ReturnName()) {	// Names match
						printf("Identity Verified: Entering Modify Reservation Menu...\n");
						reservationList[tempPIN].ModifyReservation(team, allPickups, allCompacts, allSedans, name);
						validAns = true;

						system("pause");
					}
				}
			} while (!validAns);
		}
		else if (userMenuSelection == "delete") {
			system("cls");

			bool validAns = false;
			do {
				int tempPIN;
				printf("Please enter your PIN number: ");
				std::cin >> tempPIN;
				printf("\n");

				if (tempPIN = reservationList[tempPIN].ReturnPIN()) {	// PINs match
					std::string nameFirst;
					std::string nameLast;
					std::string name;
					printf("Valid PIN. Please enter your full name:	");
					std::cin >> nameFirst >> nameLast;
					name.append(nameFirst);
					name.append(" ");
					name.append(nameLast);
					printf("\n");

					if (name == reservationList[tempPIN].ReturnName()) {	// Names match
						bool finalDeleteQ = false;
						char deleteQ;
						printf("Identity Verified: Are you sure you want to delete your reservation...\n");
						printf("(Y/N): ");
						std::cin >> deleteQ;
						printf("\n");

						if (deleteQ) {
							reservationList[tempPIN].DeleteReservation(team, allPickups, allCompacts, allSedans, name);
							reservationList.erase(tempPIN);
						}
						validAns = true;
						printf("Reservation Successfully Deleted.\n");

						system("pause");
					}
				}
			} while (!validAns);
		}
		else if (userMenuSelection == "display") {
			Reservation dispRes;
			dispRes.Display(allPickups, allCompacts, allSedans);

			system("pause");
		}
		else if (userMenuSelection == "manifest") {
			system("cls");
			std::string passwordAttempt;

			printf("System Admin Command Access requires verification. Please enter your valid System Admin Password\n");
			printf("(note: you will only have one attempt before being sent back to the menu)\n");
			printf("(Password): ");
			std::cin >> passwordAttempt;
			printf("\n");

			if (passwordAttempt == systemAdminPassword) {
				std::ofstream fileOut;
				fileOut.open("all_reservations.txt");

				/* Purple Pickup */
				fileOut << "Purple Pickup:\n";
				fileOut << "\tDriver: " << team.at(0).name << "\n";
				if (allPickups[PURPLE_PICKUP].FrontSeatCheck()) {	// Front Seat Available
					fileOut << "\tFront Seat: Available\n";
				}
				else {	// Front Seat Taken
					std::string line = ManifestSeatTaken(reservationList, PURPLE_PICKUP, "Front Seat");
					fileOut << line;
				}

				/* Green Pickup */
				fileOut << "Green Pickup:\n";
				fileOut << "\tDriver: " << team.at(1).name << "\n";
				if (allPickups[GREEN_PICKUP].FrontSeatCheck()) {	// Front Seat Available
					fileOut << "\tFront Seat: Available\n";
				}
				else {	// Front Seat Taken
					std::string line = ManifestSeatTaken(reservationList, GREEN_PICKUP, "Front Seat");
					fileOut << line;
				}

				/* Black Pickup */
				fileOut << "Black Pickup:\n";
				fileOut << "\tDriver: " << team.at(2).name << "\n";
				if (allPickups[BLACK_PICKUP].FrontSeatCheck()) {	// Front Seat Available
					fileOut << "\tFront Seat: Available\n";
				}
				else {	// Front Seat Taken
					std::string line = ManifestSeatTaken(reservationList, BLACK_PICKUP, "Front Seat");
					fileOut << line;
				}

				/* Red Compact */
				fileOut << "Red Compact:\n";
				fileOut << "\tDriver: " << team.at(3).name << "\n";
				/* Front Seat Check */
				if (allCompacts[RED_COMPACT].FrontSeatCheck()) {	// Front Seat Available
					fileOut << "\tFront Seat: Available\n";
				}
				else {
					std::string line = ManifestSeatTaken(reservationList, RED_COMPACT, "Front Seat");
					fileOut << line;
				}
				/* Back Left Seat Check */
				if (allCompacts[RED_COMPACT].BackLeftSeatCheck()) {	// Back Left Seat Available
					fileOut << "\tBack Left Seat: Available\n";
				}
				else {	// Back Left Seat Taken
					std::string line = ManifestSeatTaken(reservationList, RED_COMPACT, "Back Left Seat");
					fileOut << line;
				}
				/* Back Right Seat Check */
				if (allCompacts[RED_COMPACT].BackRightSeatCheck()) {	// Back Right Seat Available
					fileOut << "\tBack Right Seat: Available\n";
				}
				else {
					std::string line = ManifestSeatTaken(reservationList, RED_COMPACT, "Back Right Seat");
					fileOut << line;
				}

				/* Blue Compact */
				fileOut << "Blue Compact:\n";
				fileOut << "\tDriver: " << team.at(4).name << "\n";
				/* Front Seat Check */
				if (allCompacts[BLUE_COMPACT].FrontSeatCheck()) {	// Front Seat Available
					fileOut << "\tFront Seat: Available\n";
				}
				else {
					std::string line = ManifestSeatTaken(reservationList, BLUE_COMPACT, "Front Seat");
					fileOut << line;
				}
				/* Back Left Seat Check */
				if (allCompacts[BLUE_COMPACT].BackLeftSeatCheck()) {	// Back Left Seat Available
					fileOut << "\tBack Left Seat: Available\n";
				}
				else {	// Back Left Seat Taken
					std::string line = ManifestSeatTaken(reservationList, BLUE_COMPACT, "Back Left Seat");
					fileOut << line;
				}
				/* Back Right Seat Check */
				if (allCompacts[BLUE_COMPACT].BackRightSeatCheck()) {	// Back Right Seat Available
					fileOut << "\tBack Right Seat: Available\n";
				}
				else {
					std::string line = ManifestSeatTaken(reservationList, BLUE_COMPACT, "Back Right Seat");
					fileOut << line;
				}

				/* Yellow Compact */
				fileOut << "Yellow Compact:\n";
				fileOut << "\tDriver: " << team.at(5).name << "\n";
				/* Front Seat Check */
				if (allCompacts[YELLOW_COMPACT].FrontSeatCheck()) {	// Front Seat Available
					fileOut << "\tFront Seat: Available\n";
				}
				else {
					std::string line = ManifestSeatTaken(reservationList, YELLOW_COMPACT, "Front Seat");
					fileOut << line;
				}
				/* Back Left Seat Check */
				if (allCompacts[YELLOW_COMPACT].BackLeftSeatCheck()) {	// Back Left Seat Available
					fileOut << "\tBack Left Seat: Available\n";
				}
				else {	// Back Left Seat Taken
					std::string line = ManifestSeatTaken(reservationList, YELLOW_COMPACT, "Back Left Seat");
					fileOut << line;
				}
				/* Back Right Seat Check */
				if (allCompacts[YELLOW_COMPACT].BackRightSeatCheck()) {	// Back Right Seat Available
					fileOut << "\tBack Right Seat: Available\n";
				}
				else {
					std::string line = ManifestSeatTaken(reservationList, YELLOW_COMPACT, "Back Right Seat");
					fileOut << line;
				}

				/* Blue Sedan */
				fileOut << "Blue Sedan:\n";
				fileOut << "\tDriver: " << team.at(6).name << "\n";
				/* Front Seat Check */
				if (allSedans[BLUE_SEDAN].FrontSeatCheck()) {	// Front Seat Available
					fileOut << "\tFront Seat: Available\n";
				}
				else {
					std::string line = ManifestSeatTaken(reservationList, BLUE_SEDAN, "Front Seat");
					fileOut << line;
				}
				/* Back Left Seat Check */
				if (allSedans[BLUE_SEDAN].BackLeftSeatCheck()) {	// Back Left Seat Available
					fileOut << "\tBack Left Seat: Available\n";
				}
				else {	// Back Left Seat Taken
					std::string line = ManifestSeatTaken(reservationList, BLUE_SEDAN, "Back Left Seat");
					fileOut << line;
				}
				/* Back Mid Seat Check */
				if (allSedans[BLUE_SEDAN].BackMidSeatCheck()) {	// Back Mid Seat Available
					fileOut << "\tBack Mid Seat: Available\n";
				}
				else {
					std::string line = ManifestSeatTaken(reservationList, BLUE_SEDAN, "Back Mid Seat");
					fileOut << line;
				}
				/* Back Right Seat Check */
				if (allSedans[BLUE_SEDAN].BackRightSeatCheck()) {	// Back Right Seat Available
					fileOut << "\tBack Right Seat: Available\n";
				}
				else {
					std::string line = ManifestSeatTaken(reservationList, BLUE_SEDAN, "Back Right Seat");
					fileOut << line;
				}

				/* Black Sedan */
				fileOut << "Black Sedan:\n";
				fileOut << "\tDriver: " << team.at(7).name << "\n";
				/* Front Seat Check */
				if (allSedans[BLACK_SEDAN].FrontSeatCheck()) {	// Front Seat Available
					fileOut << "\tFront Seat: Available\n";
				}
				else {
					std::string line = ManifestSeatTaken(reservationList, BLACK_SEDAN, "Front Seat");
					fileOut << line;
				}
				/* Back Left Seat Check */
				if (allSedans[BLACK_SEDAN].BackLeftSeatCheck()) {	// Back Left Seat Available
					fileOut << "\tBack Left Seat: Available\n";
				}
				else {	// Back Left Seat Taken
					std::string line = ManifestSeatTaken(reservationList, BLACK_SEDAN, "Back Left Seat");
					fileOut << line;
				}
				/* Back Mid Seat Check */
				if (allSedans[BLACK_SEDAN].BackMidSeatCheck()) {	// Back Mid Seat Available
					fileOut << "\tBack Mid Seat: Available\n";
				}
				else {
					std::string line = ManifestSeatTaken(reservationList, BLACK_SEDAN, "Back Mid Seat");
					fileOut << line;
				}
				/* Back Right Seat Check */
				if (allSedans[BLACK_SEDAN].BackRightSeatCheck()) {	// Back Right Seat Available
					fileOut << "\tBack Right Seat: Available\n";
				}
				else {
					std::string line = ManifestSeatTaken(reservationList, BLACK_SEDAN, "Back Right Seat");
					fileOut << line;
				}

				/* Green Sedan */
				fileOut << "Green Sedan:\n";
				fileOut << "\tDriver: " << team.at(8).name << "\n";
				/* Front Seat Check */
				if (allSedans[GREEN_SEDAN].FrontSeatCheck()) {	// Front Seat Available
					fileOut << "\tFront Seat: Available\n";
				}
				else {
					std::string line = ManifestSeatTaken(reservationList, GREEN_SEDAN, "Front Seat");
					fileOut << line;
				}
				/* Back Left Seat Check */
				if (allSedans[GREEN_SEDAN].BackLeftSeatCheck()) {	// Back Left Seat Available
					fileOut << "\tBack Left Seat: Available\n";
				}
				else {	// Back Left Seat Taken
					std::string line = ManifestSeatTaken(reservationList, GREEN_SEDAN, "Back Left Seat");
					fileOut << line;
				}
				/* Back Mid Seat Check */
				if (allSedans[GREEN_SEDAN].BackMidSeatCheck()) {	// Back Mid Seat Available
					fileOut << "\tBack Mid Seat: Available\n";
				}
				else {
					std::string line = ManifestSeatTaken(reservationList, GREEN_SEDAN, "Back Mid Seat");
					fileOut << line;
				}
				/* Back Right Seat Check */
				if (allSedans[GREEN_SEDAN].BackRightSeatCheck()) {	// Back Right Seat Available
					fileOut << "\tBack Right Seat: Available\n";
				}
				else {
					std::string line = ManifestSeatTaken(reservationList, GREEN_SEDAN, "Back Right Seat");
					fileOut << line;
				}

				fileOut.close();

				printf("Manifest successfully printed.\n");
				system("pause");
			}
			else {
				printf("Incorrect Password. Returning to menu.\n");
				system("pause");
			}
		}
		else if (userMenuSelection == "print") {
			std::string carColor;
			std::string carType;

			printf("Which vehicle would you like to print the manifest of?\n");
			printf("(Ex: 'Green Sedan'): ");
			std::cin >> carColor >> carType;
			printf("\n");

			/* Determines selected vehicle and runs Display and exports manifest */
			if (carType == "Pickup") {	// Vehicle is pickup
				if (carColor == "Purple") {	// Purple Pickup
					printf("Purple Pickup:\n");
					allPickups[PURPLE_PICKUP].Display();

					std::ofstream fileOut;
					fileOut.open("purple_pickup.txt");

					fileOut << "Purple Pickup:\n";
					fileOut << "\tDriver: " << team.at(0).name << "\n";
					if (allPickups[PURPLE_PICKUP].FrontSeatCheck()) {	// Front Seat Available
						fileOut << "\tFront Seat: Available\n";
					}
					else {	// Front Seat Taken
						std::string line = ManifestSeatTaken(reservationList, PURPLE_PICKUP, "Front Seat");
						fileOut << line;
					}

					fileOut.close();
				}
				else if (carColor == "Green") {	// Green Pickup
					allPickups[GREEN_PICKUP].Display();

					std::ofstream fileOut;
					fileOut.open("green_pickup.txt");

					fileOut << "Green Pickup:\n";
					fileOut << "\tDriver: " << team.at(1).name << "\n";
					if (allPickups[GREEN_PICKUP].FrontSeatCheck()) {	// Front Seat Available
						fileOut << "\tFront Seat: Available\n";
					}
					else {	// Front Seat Taken
						std::string line = ManifestSeatTaken(reservationList, GREEN_PICKUP, "Front Seat");
						fileOut << line;
					}

					fileOut.close();
				}
				else if (carColor == "Black") {	// Black Pickup
					allPickups[BLACK_PICKUP].Display();

					std::ofstream fileOut;
					fileOut.open("black_pickup.txt");

					fileOut << "Black Pickup:\n";
					fileOut << "\tDriver: " << team.at(2).name << "\n";
					if (allPickups[BLACK_PICKUP].FrontSeatCheck()) {	// Front Seat Available
						fileOut << "\tFront Seat: Available\n";
					}
					else {	// Front Seat Taken
						std::string line = ManifestSeatTaken(reservationList, BLACK_PICKUP, "Front Seat");
						fileOut << line;
					}

					fileOut.close();
				}
			}
			else if (carType == "Compact") {	// Vehicle is compact
				if (carColor == "Red") {	// Red Compact
					allCompacts[RED_COMPACT].Display();

					std::ofstream fileOut;
					fileOut.open("red_compact.txt");

					fileOut << "Red Compact:\n";
					fileOut << "\tDriver: " << team.at(3).name << "\n";
					/* Front Seat Check */
					if (allCompacts[RED_COMPACT].FrontSeatCheck()) {	// Front Seat Available
						fileOut << "\tFront Seat: Available\n";
					}
					else {
						std::string line = ManifestSeatTaken(reservationList, RED_COMPACT, "Front Seat");
						fileOut << line;
					}
					/* Back Left Seat Check */
					if (allCompacts[RED_COMPACT].BackLeftSeatCheck()) {	// Back Left Seat Available
						fileOut << "\tBack Left Seat: Available\n";
					}
					else {	// Back Left Seat Taken
						std::string line = ManifestSeatTaken(reservationList, RED_COMPACT, "Back Left Seat");
						fileOut << line;
					}
					/* Back Right Seat Check */
					if (allCompacts[RED_COMPACT].BackRightSeatCheck()) {	// Back Right Seat Available
						fileOut << "\tBack Right Seat: Available\n";
					}
					else {
						std::string line = ManifestSeatTaken(reservationList, RED_COMPACT, "Back Right Seat");
						fileOut << line;
					}

					fileOut.close();
				}
				else if (carColor == "Blue") {	// Blue Compact
					allCompacts[BLUE_COMPACT].Display();

					std::ofstream fileOut;
					fileOut.open("blue_compact.txt");

					fileOut << "Blue Compact:\n";
					fileOut << "\tDriver: " << team.at(4).name << "\n";
					/* Front Seat Check */
					if (allCompacts[BLUE_COMPACT].FrontSeatCheck()) {	// Front Seat Available
						fileOut << "\tFront Seat: Available\n";
					}
					else {
						std::string line = ManifestSeatTaken(reservationList, BLUE_COMPACT, "Front Seat");
						fileOut << line;
					}
					/* Back Left Seat Check */
					if (allCompacts[BLUE_COMPACT].BackLeftSeatCheck()) {	// Back Left Seat Available
						fileOut << "\tBack Left Seat: Available\n";
					}
					else {	// Back Left Seat Taken
						std::string line = ManifestSeatTaken(reservationList, BLUE_COMPACT, "Back Left Seat");
						fileOut << line;
					}
					/* Back Right Seat Check */
					if (allCompacts[BLUE_COMPACT].BackRightSeatCheck()) {	// Back Right Seat Available
						fileOut << "\tBack Right Seat: Available\n";
					}
					else {
						std::string line = ManifestSeatTaken(reservationList, BLUE_COMPACT, "Back Right Seat");
						fileOut << line;
					}

					fileOut.close();
				}
				else if (carColor == "Yellow") {	// Yellow Compact
					allCompacts[YELLOW_COMPACT].Display();

					std::ofstream fileOut;
					fileOut.open("yellow_compact.txt");

					fileOut << "Yellow Compact:\n";
					fileOut << "\tDriver: " << team.at(5).name << "\n";
					/* Front Seat Check */
					if (allCompacts[YELLOW_COMPACT].FrontSeatCheck()) {	// Front Seat Available
						fileOut << "\tFront Seat: Available\n";
					}
					else {
						std::string line = ManifestSeatTaken(reservationList, YELLOW_COMPACT, "Front Seat");
						fileOut << line;
					}
					/* Back Left Seat Check */
					if (allCompacts[YELLOW_COMPACT].BackLeftSeatCheck()) {	// Back Left Seat Available
						fileOut << "\tBack Left Seat: Available\n";
					}
					else {	// Back Left Seat Taken
						std::string line = ManifestSeatTaken(reservationList, YELLOW_COMPACT, "Back Left Seat");
						fileOut << line;
					}
					/* Back Right Seat Check */
					if (allCompacts[YELLOW_COMPACT].BackRightSeatCheck()) {	// Back Right Seat Available
						fileOut << "\tBack Right Seat: Available\n";
					}
					else {
						std::string line = ManifestSeatTaken(reservationList, YELLOW_COMPACT, "Back Right Seat");
						fileOut << line;
					}

					fileOut.close();
				}
			}
			else if (carType == "Sedan") {	// Vehicle is sedan
				if (carColor == "Blue") {	// Blue Sedan
					allSedans[BLUE_SEDAN].Display();

					std::ofstream fileOut;
					fileOut.open("blue_sedan.txt");

					fileOut << "Blue Sedan:\n";
					fileOut << "\tDriver: " << team.at(6).name << "\n";
					/* Front Seat Check */
					if (allSedans[BLUE_SEDAN].FrontSeatCheck()) {	// Front Seat Available
						fileOut << "\tFront Seat: Available\n";
					}
					else {
						std::string line = ManifestSeatTaken(reservationList, BLUE_SEDAN, "Front Seat");
						fileOut << line;
					}
					/* Back Left Seat Check */
					if (allSedans[BLUE_SEDAN].BackLeftSeatCheck()) {	// Back Left Seat Available
						fileOut << "\tBack Left Seat: Available\n";
					}
					else {	// Back Left Seat Taken
						std::string line = ManifestSeatTaken(reservationList, BLUE_SEDAN, "Back Left Seat");
						fileOut << line;
					}
					/* Back Mid Seat Check */
					if (allSedans[BLUE_SEDAN].BackMidSeatCheck()) {	// Back Mid Seat Available
						fileOut << "\tBack Mid Seat: Available\n";
					}
					else {
						std::string line = ManifestSeatTaken(reservationList, BLUE_SEDAN, "Back Mid Seat");
						fileOut << line;
					}
					/* Back Right Seat Check */
					if (allSedans[BLUE_SEDAN].BackRightSeatCheck()) {	// Back Right Seat Available
						fileOut << "\tBack Right Seat: Available\n";
					}
					else {
						std::string line = ManifestSeatTaken(reservationList, BLUE_SEDAN, "Back Right Seat");
						fileOut << line;
					}

					fileOut.close();
				}
				else if (carColor == "Black") {	// Black Sedan
					allSedans[BLACK_SEDAN].Display();

					std::ofstream fileOut;
					fileOut.open("black_sedan.txt");

					fileOut << "Black Sedan:\n";
					fileOut << "\tDriver: " << team.at(7).name << "\n";
					/* Front Seat Check */
					if (allSedans[BLACK_SEDAN].FrontSeatCheck()) {	// Front Seat Available
						fileOut << "\tFront Seat: Available\n";
					}
					else {
						std::string line = ManifestSeatTaken(reservationList, BLACK_SEDAN, "Front Seat");
						fileOut << line;
					}
					/* Back Left Seat Check */
					if (allSedans[BLACK_SEDAN].BackLeftSeatCheck()) {	// Back Left Seat Available
						fileOut << "\tBack Left Seat: Available\n";
					}
					else {	// Back Left Seat Taken
						std::string line = ManifestSeatTaken(reservationList, BLACK_SEDAN, "Back Left Seat");
						fileOut << line;
					}
					/* Back Mid Seat Check */
					if (allSedans[BLACK_SEDAN].BackMidSeatCheck()) {	// Back Mid Seat Available
						fileOut << "\tBack Mid Seat: Available\n";
					}
					else {
						std::string line = ManifestSeatTaken(reservationList, BLACK_SEDAN, "Back Mid Seat");
						fileOut << line;
					}
					/* Back Right Seat Check */
					if (allSedans[BLACK_SEDAN].BackRightSeatCheck()) {	// Back Right Seat Available
						fileOut << "\tBack Right Seat: Available\n";
					}
					else {
						std::string line = ManifestSeatTaken(reservationList, BLACK_SEDAN, "Back Right Seat");
						fileOut << line;
					}

					fileOut.close();
				}
				else if (carColor == "Green") {	// Green Sedan
					allSedans[GREEN_SEDAN].Display();

					std::ofstream fileOut;
					fileOut.open("green_sedan.txt");

					fileOut << "Green Sedan:\n";
					fileOut << "\tDriver: " << team.at(8).name << "\n";
					/* Front Seat Check */
					if (allSedans[GREEN_SEDAN].FrontSeatCheck()) {	// Front Seat Available
						fileOut << "\tFront Seat: Available\n";
					}
					else {
						std::string line = ManifestSeatTaken(reservationList, GREEN_SEDAN, "Front Seat");
						fileOut << line;
					}
					/* Back Left Seat Check */
					if (allSedans[GREEN_SEDAN].BackLeftSeatCheck()) {	// Back Left Seat Available
						fileOut << "\tBack Left Seat: Available\n";
					}
					else {	// Back Left Seat Taken
						std::string line = ManifestSeatTaken(reservationList, GREEN_SEDAN, "Back Left Seat");
						fileOut << line;
					}
					/* Back Mid Seat Check */
					if (allSedans[GREEN_SEDAN].BackMidSeatCheck()) {	// Back Mid Seat Available
						fileOut << "\tBack Mid Seat: Available\n";
					}
					else {
						std::string line = ManifestSeatTaken(reservationList, GREEN_SEDAN, "Back Mid Seat");
						fileOut << line;
					}
					/* Back Right Seat Check */
					if (allSedans[GREEN_SEDAN].BackRightSeatCheck()) {	// Back Right Seat Available
						fileOut << "\tBack Right Seat: Available\n";
					}
					else {
						std::string line = ManifestSeatTaken(reservationList, GREEN_SEDAN, "Back Right Seat");
						fileOut << line;
					}

					fileOut.close();
				}
			}

			system("pause");
		}
		else if (userMenuSelection == "quit") { quitMenu = true; }
	} while (!quitMenu);

	return 0;
}