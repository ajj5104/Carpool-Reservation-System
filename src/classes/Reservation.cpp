/************************************************/
/* Title: Reservation.cpp						*/
/* Developer: Anthony Jayson					*/
/* Description: Contains everything that makes	*/
/* reservations possible.						*/
/************************************************/
#include "Reservation.h"
#include <iostream>

/// <summary>
/// Default Constructor, my program wants one, although I do not believe it will ever be needed
/// </summary>
Reservation::Reservation()
{
	passengerName = "Unknown";
	pinNumber = 000;
	vehicleIdentifier = DEFAULT;
	seatIdentifier = "Unknown";
}
/// <summary>
/// Constructor, acts as the Create Reservation function
/// </summary>
/// <param name="team"></param>
/// <param name="allPickups"></param>
/// <param name="allCompacts"></param>
/// <param name="allSedans"></param>
Reservation::Reservation(std::vector<Player>& team, std::map<Vehicle_Identifiers, Pickup>& allPickups,
	std::map<Vehicle_Identifiers, Compact>& allCompacts, std::map<Vehicle_Identifiers, Sedan>& allSedans)
{
	system("cls");

	/* Gets passenger's name and checks if they are a team member and have a valid number of credits */
	std::string nameCheck;
	std::string nameCheckLast;
	bool validName = false;
	Player currUser("temp", 0);	// Player that holds a temporary copy of the user

	printf("Please enter the passenger's full name and ENTER: ");
	std::cin >> nameCheck >> nameCheckLast;
	nameCheck.append(" ");
	nameCheck.append(nameCheckLast);

	try {
		for (auto playerITR : team) {
			if (nameCheck == playerITR.name) {
				if (playerITR.currCredits <= 0) {
					throw 2;
				}

				std::cout << "Access Granted: " << nameCheck << " has " << playerITR.currCredits << " credits remaining." << std::endl;
				system("pause");
				currUser.name = playerITR.name;
				currUser.currCredits = playerITR.currCredits;
				validName = true;
				break;
			}
		}

		if (!validName) {
			throw 1;
		}
	}
	catch (int errorCode) {
		if (errorCode == 1) {
			printf("ERROR: The name you entered is not a part of the team database. Exiting program.\n");
		}
		else if (errorCode == 2) {
			printf("ERROR: You have zero remaining credits. Please find an alternative mode of transportation. Exiting program.\n");
		}

		exit(errorCode);
	}

	/* Print diagram of all available seats */
	Display(allPickups, allCompacts, allSedans);

	/* User selects the details of their reservation */
	std::string seatChoice;
	bool properSeatSelection = false;	// Value set to true once a proper selection to the below question is made

	do {
		printf("Would you like to select your seat by category or by seat in vehicle?\n");
		printf("(seat/category): ");
		std::cin >> seatChoice;

		if (seatChoice == "category" || seatChoice == "seat") { properSeatSelection = true; }
	} while (!properSeatSelection);

	if (seatChoice == "category") {
		bool wasResFilled = false;	// Value set to true once a vehicle's seat is changed so that it will not try to fill multiple seats with the same person

		do {
			system("cls");
			int choice;
			printf("Please enter the number of credits you would like to spend on your seat (1, 2, 3, 5): ");
			std::cin >> choice;

			switch (choice) {
			case 5:
				/* Check Pickups */
				for (auto& PickupITR : allPickups) {
					if (!wasResFilled) {	// Reservation is unfilled
						if (!PickupITR.second.AllSeatCheck()) {	// Vehicle is not full
							if (PickupITR.second.FrontSeatCheck()) {	// Front Seat is available
								if (currUser.currCredits >= 5) {	// User has enough credits
									/* Updates external databases */
									PickupITR.second.ReserveFrontSeat();
									currUser.currCredits -= 5;

									/* Updates internal database */
									this->passengerName = currUser.name;
									this->seatIdentifier = "Front Seat";
									this->vehicleIdentifier = PickupITR.first;
									wasResFilled = true;
								}
							}
						}
					}
				}

				/* Check Compacts */
				for (auto& CompactITR : allCompacts) {
					if (!wasResFilled) {	// Reservation is unfilled
						if (!CompactITR.second.AllSeatCheck()) {	// Vehicle is not full
							if (CompactITR.second.FrontSeatCheck()) {	// Front Seat is available
								if (currUser.currCredits >= 5) {	// User has enough credits
									/* Updates external databases */
									CompactITR.second.ReserveFrontSeat();
									currUser.currCredits -= 5;

									/* Updates internal database */
									this->passengerName = currUser.name;
									this->seatIdentifier = "Front Seat";
									this->vehicleIdentifier = CompactITR.first;
									wasResFilled = true;
								}
							}
						}
					}
				}

				/* Check Sedans */
				for (auto& SedanITR : allSedans) {
					if (!wasResFilled) {	// Reservation is unfilled
						if (!SedanITR.second.AllSeatCheck()) {	// Vehicle is not full
							if (SedanITR.second.FrontSeatCheck()) {	// Front Seat is available
								if (currUser.currCredits >= 5) {	// User has enough credits
									/* Updates external databases */
									SedanITR.second.ReserveFrontSeat();
									currUser.currCredits -= 5;

									/* Updates internal database */
									this->passengerName = currUser.name;
									this->seatIdentifier = "Front Seat";
									this->vehicleIdentifier = SedanITR.first;
									wasResFilled = true;
								}
							}
						}
					}
				}

				break;
			case 3:
				/* Check Compacts */
				for (auto& CompactITR : allCompacts) {
					if (!wasResFilled) {	// Reservation is unfilled
						if (!CompactITR.second.AllSeatCheck()) {	// Vehicle is not full
							if (CompactITR.second.BackLeftSeatCheck() || CompactITR.second.BackRightSeatCheck()) {	// Back Left Seat or Back Right Seat is avail
								if (currUser.currCredits >= 3) {	// User has enough credits
									/* Updates external databases */
									if (CompactITR.second.BackLeftSeatCheck()) {	// Back Left Seat avail
										CompactITR.second.ReserveBackLeftSeat();
										this->seatIdentifier = "Back Left Seat";
									}
									else {	// Back Right Seat Avail
										CompactITR.second.ReserveBackRightSeat();
										this->seatIdentifier = "Back Right Seat";
									}
									currUser.currCredits -= 3;

									/* Updates internal databases */
									this->passengerName = currUser.name;
									this->vehicleIdentifier = CompactITR.first;
									wasResFilled = true;
								}
							}
						}

					}
				}

				break;
			case 2:
				/* Check Sedans */
				for (auto& SedanITR : allSedans) {
					if (!wasResFilled) {	// Reservation is unfilled
						if (!SedanITR.second.AllSeatCheck()) {	// Vehicle is not full
							if (SedanITR.second.BackLeftSeatCheck() || SedanITR.second.BackRightSeatCheck()) {	// Back Left Seat or Back Right Seat is avail
								if (currUser.currCredits >= 2) {	// User has enough credits
									/* Updates external databases */
									if (SedanITR.second.BackLeftSeatCheck()) {	// Back Left Seat avail
										SedanITR.second.ReserveBackLeftSeat();
										this->seatIdentifier = "Back Left Seat";
									}
									else {	// Back Right Seat avail
										SedanITR.second.ReserveBackRightSeat();
										this->seatIdentifier = "Back Right Seat";
									}
									currUser.currCredits -= 2;

									/* Updates internal database */
									this->passengerName = currUser.name;
									this->vehicleIdentifier = SedanITR.first;
									wasResFilled = true;
								}
							}
						}
					}
				}

				break;
			case 1:
				/* Check Sedans */
				for (auto& SedanITR : allSedans) {
					if (!wasResFilled) {	// Reservation not filled
						if (!SedanITR.second.AllSeatCheck()) {	// Vehicle is not full
							if (SedanITR.second.BackMidSeatCheck()) {	// Back Mid Seat avail
								if (currUser.currCredits >= 1) {	// User has enough credits
									/* Updates external databases */
									SedanITR.second.ReserveBackMidSeat();
									currUser.currCredits -= 1;

									/* Updates internal database */
									this->passengerName = currUser.name;
									this->seatIdentifier = "Back Mid Seat";
									this->vehicleIdentifier = SedanITR.first;
									wasResFilled = true;
								}
							}
						}
					}
				}

				break;
			default:
				printf("ERROR: Reservation was unable to be completed. Returning to category selection.\n");
				break;
			}
		} while (!wasResFilled);
	}
	else if (seatChoice == "seat") {
		bool properCarSelection = false;
		bool properSS = false;
		std::string userCar;
		std::string userSeat;

		do {	// Checks for proper car selection
			system("cls");
			std::string userCarColorSelection;
			std::string userCarClassSelection;
			printf("Please enter the name of the vehicle you would like to be seated in (ex: 'Green Sedan'): ");
			std::cin >> userCarColorSelection >> userCarClassSelection;
			userCarColorSelection.append(" ");
			userCarColorSelection.append(userCarClassSelection);
			userCar = userCarColorSelection;

			if (userCar == "Purple Pickup" || userCar == "Green Pickup" || userCar == "Black Pickup"
				|| userCar == "Red Compact" || userCar == "Blue Compact" || userCar == "Yellow Compact"
				|| userCar == "Blue Sedan" || userCar == "Black Sedan" || userCar == "Green Sedan") {

				/* Checks that the vehicle selected is empty */
				enum Vehicle_Identifiers uVI = DEFAULT;	// userVehicleIdentifier

				if (userCar == "Purple Pickup") {
					uVI = PURPLE_PICKUP;
				}
				else if (userCar == "Green Pickup") {
					uVI = GREEN_PICKUP;
				}
				else if (userCar == "Black Pickup") {
					uVI = BLACK_PICKUP;
				}
				else if (userCar == "Red Compact") {
					uVI = RED_COMPACT;
				}
				else if (userCar == "Blue Compact") {
					uVI = BLUE_COMPACT;
				}
				else if (userCar == "Yellow Compact") {
					uVI = YELLOW_COMPACT;
				}
				else if (userCar == "Blue Sedan") {
					uVI = BLUE_SEDAN;
				}
				else if (userCar == "Black Sedan") {
					uVI = BLACK_SEDAN;
				}
				else if (userCar == "Green Sedan") {
					uVI = GREEN_SEDAN;
				}

				if (uVI == PURPLE_PICKUP) {
					auto PickupITR = allPickups.at(PURPLE_PICKUP);
					if (!PickupITR.AllSeatCheck()) {	// Vehicle is not full
						properCarSelection = true;
					}
				}
				else if (uVI == GREEN_PICKUP) {
					auto PickupITR = allPickups.at(GREEN_PICKUP);
					if (!PickupITR.AllSeatCheck()) {	// Vehicle is not full
						properCarSelection = true;
					}
				}
				else if (uVI == BLACK_PICKUP) {
					auto PickupITR = allPickups.at(BLACK_PICKUP);
					if (!PickupITR.AllSeatCheck()) {	// Vehicle is not full
						properCarSelection = true;
					}
				}
				else if (uVI == RED_COMPACT) {
					auto CompactITR = allCompacts.at(RED_COMPACT);
					if (!CompactITR.AllSeatCheck()) {	// Vehicle is not full
						properCarSelection = true;
					}
				}
				else if (uVI == BLUE_COMPACT) {
					auto CompactITR = allCompacts.at(BLUE_COMPACT);
					if (!CompactITR.AllSeatCheck()) {	// Vehicle is not full
						properCarSelection = true;
					}
				}
				else if (uVI == YELLOW_COMPACT) {
					auto CompactITR = allCompacts.at(YELLOW_COMPACT);
					if (!CompactITR.AllSeatCheck()) {	// Vehicle is not full
						properCarSelection = true;
					}
				}
				else if (uVI == BLUE_SEDAN) {
					auto SedanITR = allSedans.at(BLUE_SEDAN);
					if (!SedanITR.AllSeatCheck()) {	// Vehicle is not full
						properCarSelection = true;
					}
				}
				else if (uVI == BLACK_SEDAN) {
					auto SedanITR = allSedans.at(BLACK_SEDAN);
					if (!SedanITR.AllSeatCheck()) {	// Vehicle is not full
						properCarSelection = true;
					}
				}
				else if (uVI == GREEN_SEDAN) {
					auto SedanITR = allSedans.at(GREEN_SEDAN);
					if (!SedanITR.AllSeatCheck()) {	// Vehicle is not full
						properCarSelection = true;
					}
				}
			}
		} while (!properCarSelection);

		/* Displays the selected car */
		enum Vehicle_Identifiers uVI = DEFAULT;	// userVehicleIdentifier

		if (userCar == "Purple Pickup") {
			auto PickupITR = allPickups.at(PURPLE_PICKUP);
			uVI = PURPLE_PICKUP;
			PickupITR.Display();
		}
		else if (userCar == "Green Pickup") {
			auto PickupITR = allPickups.at(GREEN_PICKUP);
			uVI = GREEN_PICKUP;
			PickupITR.Display();
		}
		else if (userCar == "Black Pickup") {
			auto PickupITR = allPickups.at(BLACK_PICKUP);
			uVI = BLACK_PICKUP;
			PickupITR.Display();
		}
		else if (userCar == "Red Compact") {
			auto CompactITR = allCompacts.at(RED_COMPACT);
			uVI = RED_COMPACT;
			CompactITR.Display();
		}
		else if (userCar == "Blue Compact") {
			auto CompactITR = allCompacts.at(BLUE_COMPACT);
			uVI = BLUE_COMPACT;
			CompactITR.Display();
		}
		else if (userCar == "Yellow Compact") {
			auto CompactITR = allCompacts.at(YELLOW_COMPACT);
			uVI = YELLOW_COMPACT;
			CompactITR.Display();
		}
		else if (userCar == "Blue Sedan") {
			auto SedanITR = allSedans.at(BLUE_SEDAN);
			uVI = BLUE_SEDAN;
			SedanITR.Display();
		}
		else if (userCar == "Black Sedan") {
			auto SedanITR = allSedans.at(BLACK_SEDAN);
			uVI = BLACK_SEDAN;
			SedanITR.Display();
		}
		else if (userCar == "Green Sedan") {
			auto SedanITR = allSedans.at(GREEN_SEDAN);
			uVI = GREEN_SEDAN;
			SedanITR.Display();
		}

		do {	// Checks for proper seat selection
			system("cls");

			/* User Selected Pickup */
			if (uVI == PURPLE_PICKUP || uVI == GREEN_PICKUP || uVI == BLACK_PICKUP) {
				printf("Automatically selecting front seat reservation for ");
				std::cout << userCar << std::endl;

				for (auto& PickupITR : allPickups) {
					if (PickupITR.first == uVI) {	// Correct Vehicle
						if (PickupITR.second.FrontSeatCheck()) {	// Front Seat avail
							if (currUser.currCredits >= 5) {
								/* Updates external databases */
								PickupITR.second.ReserveFrontSeat();
								currUser.currCredits -= 5;

								/* Updates internal database */
								this->passengerName = currUser.name;
								this->seatIdentifier = "Front Seat";
								this->vehicleIdentifier = PickupITR.first;
								properSS = true;
							}
						}
					}
				}
			}
			/* User Selected Compact */
			else if (uVI == RED_COMPACT || uVI == BLUE_COMPACT || uVI == YELLOW_COMPACT) {
				std::string userSeatRow;
				bool validAns = false;

				do {
					printf("Would you like a front seat or a back seat (Front/Back): ");
					std::cin >> userSeatRow;

					/* Sends program to proper row */
					if (userSeatRow == "Front") {
						printf("Automatically selecting front seat reservation for ");
						std::cout << userCar << std::endl;

						for (auto& CompactITR : allCompacts) {
							if (CompactITR.first == uVI) {	// Correct Vehicle
								if (CompactITR.second.FrontSeatCheck()) {	// Front Seat avail
									if (currUser.currCredits >= 5) {	// User has enough credits
										/* Updates external databases */
										CompactITR.second.ReserveFrontSeat();
										currUser.currCredits -= 5;

										/* Updates internal database */
										this->passengerName = currUser.name;
										this->seatIdentifier = "Front Seat";
										this->vehicleIdentifier = CompactITR.first;
										validAns = true;
										properSS = true;
									}
								}
							}
						}
					}
					else if (userSeatRow == "Back") {
						printf("Automatically selecting back seat reservation for ");
						std::cout << userCar << std::endl;

						for (auto& CompactITR : allCompacts) {
							if (CompactITR.first == uVI) {	// Correct Vehicle
								if (CompactITR.second.BackLeftSeatCheck() || CompactITR.second.BackRightSeatCheck()) {	// Some Back Seat avail
									if (currUser.currCredits >= 3) {	// User has enough credits
										/* Updates external databases */
										if (CompactITR.second.BackLeftSeatCheck()) {
											CompactITR.second.ReserveBackLeftSeat();
											this->seatIdentifier = "Back Left Seat";
										}
										else {
											CompactITR.second.ReserveBackRightSeat();
											this->seatIdentifier = "Back Right Seat";
										}
										currUser.currCredits -= 3;

										/* Updates internal database */
										this->passengerName = currUser.name;
										this->vehicleIdentifier = CompactITR.first;
										validAns = true;
										properSS = true;
									}
								}
							}
						}
					}
				} while (!validAns);
			}
			/* User Selected Sedan */
			else if (uVI == BLUE_SEDAN || uVI == BLACK_SEDAN || uVI == GREEN_SEDAN) {
				std::string userSeatRow;
				bool validAns = false;

				do {
					printf("Would you like a front seat, back mid seat, or back outside seat (Front/BMid/BOuter): ");
					std::cin >> userSeatRow;

					/* Sends program to proper spot */
					if (userSeatRow == "Front") {
						printf("Automatically selecting front seat reservation for ");
						std::cout << userCar << std::endl;

						for (auto& SedanITR : allSedans) {
							if (SedanITR.first == uVI) {	// Correct Vehicle
								if (SedanITR.second.FrontSeatCheck()) {	// Front Seat avail
									if (currUser.currCredits >= 5) {	// User has enough credits
										/* Updates external databases */
										SedanITR.second.ReserveFrontSeat();
										currUser.currCredits -= 5;

										/* Updates internal database */
										this->passengerName = currUser.name;
										this->seatIdentifier = "Front Seat";
										this->vehicleIdentifier = SedanITR.first;
										validAns = true;
										properSS = true;
									}
								}
							}
						}
					}
					else if (userSeatRow == "BMid") {
							printf("Automatically selecting front seat reservation for ");
							std::cout << userCar << std::endl;

							for (auto& SedanITR : allSedans) {
								if (SedanITR.first == uVI) {	// Correct Vehicle
									if (SedanITR.second.BackMidSeatCheck()) {	// Back Mid Seat avail
										if (currUser.currCredits >= 1) {	// User has enough credits
											/* Updates external databases */
											SedanITR.second.ReserveBackMidSeat();
											currUser.currCredits -= 1;

											/* Updates internal database */
											this->passengerName = currUser.name;
											this->seatIdentifier = "Back Mid Seat";
											this->vehicleIdentifier = SedanITR.first;
											validAns = true;
											properSS = true;
										}
								}
							}
						}
					}
					else if (userSeatRow == "BOuter") {
						printf("Automatically selecting front seat reservation for ");
						std::cout << userCar << std::endl;

						for (auto& SedanITR : allSedans) {
							if (SedanITR.first == uVI) {	// Correct Vehicle
								if (SedanITR.second.BackLeftSeatCheck() || SedanITR.second.BackRightSeatCheck()) {	// Some Back Outer Seat avail
									if (currUser.currCredits >= 2) {	// User has enough credits
										/* Updates external databases */
										if (SedanITR.second.BackLeftSeatCheck()) {
											SedanITR.second.ReserveBackLeftSeat();
											this->seatIdentifier = "Back Left Seat";
										}
										else {
											SedanITR.second.ReserveBackRightSeat();
											this->seatIdentifier = "Back Right Seat";
										}
										currUser.currCredits -= 2;

										/* Updates internal databases */
										this->passengerName = currUser.name;
										this->vehicleIdentifier = SedanITR.first;
										validAns = true;
										properSS = true;
									}
								}
							}
						}
					}
				} while (!validAns);
			}

		} while (!properSS);
	}

	/* Provides PIN */
	srand(time(NULL));	// Gives a random seed
	pinNumber = rand() % 1000;	// Gives a random three digit number

	/* Updates Player in Team */
	for (auto& playerITR : team) {
		if (currUser.name == playerITR.name) {
			playerITR.name = currUser.name;
			playerITR.currCredits = currUser.currCredits;
		}
	}
}
/// <summary>
/// Allows the user to modify their reservation
/// </summary>
/// <param name="team">
/// Vector of the team
/// </param>
/// <param name="allPickups">
/// Map containing pickups
/// </param>
/// <param name="allCompacts">
/// Map containing compacts
/// </param>
/// <param name="allSedans">
/// Map containing sedans
/// </param>
/// <param name="name">
/// Name associated with the reservation
/// </param>
void Reservation::ModifyReservation(std::vector<Player>& team, std::map<Vehicle_Identifiers, Pickup>& allPickups,
	std::map<Vehicle_Identifiers, Compact>& allCompacts, std::map<Vehicle_Identifiers, Sedan>& allSedans,
	const std::string& name)
{
	/* Creates currUser */
	Player currUser("temp", 0);	// Player that holds a temporary copy of the user

	for (auto playerITR : team) {
		if (name == playerITR.name) {
			currUser.name = playerITR.name;
			currUser.currCredits = playerITR.currCredits;
			break;
		}
	}

	/* Removes Prior Reservation Details from External Databases */
	/* Prior Reservation Pickup */
	if (vehicleIdentifier == PURPLE_PICKUP) {	// Purple Pickup Reserved
		auto& PickupITR = allPickups[PURPLE_PICKUP];

		if (seatIdentifier == "Front Seat") {	// Front Seat Reserved
			PickupITR.UnResFrontSeat();
			currUser.currCredits += 5;
		}
	}
	else if (vehicleIdentifier == GREEN_PICKUP) {	// Green Pickup Reserved
		auto& PickupITR = allPickups[GREEN_PICKUP];

		if (seatIdentifier == "Front Seat") {	// Front Seat Reserved
			PickupITR.UnResFrontSeat();
			currUser.currCredits += 5;
		}
	}
	else if (vehicleIdentifier == BLACK_PICKUP) {	// Black Pickup Reserved
		auto& PickupITR = allPickups[BLACK_PICKUP];

		if (seatIdentifier == "Front Seat") {	// Front Seat Reserved
			PickupITR.UnResFrontSeat();
			currUser.currCredits += 5;
		}
	}
	/* Prior Reservation Compact */
	else if (vehicleIdentifier == RED_COMPACT) {	// Red Compact Reserved
		auto& CompactITR = allCompacts[RED_COMPACT];

		if (seatIdentifier == "Front Seat") {	// Front Seat Reserved
			CompactITR.UnResFrontSeat();
			currUser.currCredits += 5;
		}
		else if (seatIdentifier == "Back Left Seat") {	// Back Left Seat Reserved
			CompactITR.UnResBackLeftSeat();
			currUser.currCredits += 3;
		}
		else if (seatIdentifier == "Back Right Seat") {	// Back Right Seat Reserved
			CompactITR.UnResBackRightSeat();
			currUser.currCredits += 3;
		}
	}
	else if (vehicleIdentifier == BLUE_COMPACT) {	// Blue Compact Reserved
		auto& CompactITR = allCompacts[BLUE_COMPACT];

		if (seatIdentifier == "Front Seat") {	// Front Seat Reserved
			CompactITR.UnResFrontSeat();
			currUser.currCredits += 5;
		}
		else if (seatIdentifier == "Back Left Seat") {	// Back Left Seat Reserved
			CompactITR.UnResBackLeftSeat();
			currUser.currCredits += 3;
		}
		else if (seatIdentifier == "Back Right Seat") {	// Back Right Seat Reserved
			CompactITR.UnResBackRightSeat();
			currUser.currCredits += 3;
		}
	}
	else if (vehicleIdentifier == YELLOW_COMPACT) {	// Yellow Compact Reserved
		auto& CompactITR = allCompacts[YELLOW_COMPACT];

		if (seatIdentifier == "Front Seat") {	// Front Seat Reserved
			CompactITR.UnResFrontSeat();
			currUser.currCredits += 5;
		}
		else if (seatIdentifier == "Back Left Seat") {	// Back Left Seat Reserved
			CompactITR.UnResBackLeftSeat();
			currUser.currCredits += 3;
		}
		else if (seatIdentifier == "Back Right Seat") {	// Back Right Seat Reserved
			CompactITR.UnResBackRightSeat();
			currUser.currCredits += 3;
		}
	}
	/* Prior Reservation Sedan */
	else if (vehicleIdentifier == BLUE_SEDAN) {	// Blue Sedan Reserved
		auto& SedanITR = allSedans[BLUE_SEDAN];

		if (seatIdentifier == "Front Seat") {	// Front Seat Reserved
			SedanITR.UnResFrontSeat();
			currUser.currCredits += 5;
		}
		else if (seatIdentifier == "Back Left Seat") {	// Back Left Seat Reserved
			SedanITR.UnResBackLeftSeat();
			currUser.currCredits += 2;
		}
		else if (seatIdentifier == "Back Mid Seat") {	// Back Mid Seat Reserved
			SedanITR.UnResBackMidSeat();
			currUser.currCredits += 1;
		}
		else if (seatIdentifier == "Back Right Seat") {	// Back Right Seat Reserved
			SedanITR.UnResBackRightSeat();
			currUser.currCredits += 2;
		}
	}
	else if (vehicleIdentifier == BLACK_SEDAN) {	// Black Sedan Reserved
		auto& SedanITR = allSedans[BLACK_SEDAN];

		if (seatIdentifier == "Front Seat") {	// Front Seat Reserved
			SedanITR.UnResFrontSeat();
			currUser.currCredits += 5;
		}
		else if (seatIdentifier == "Back Left Seat") {	// Back Left Seat Reserved
			SedanITR.UnResBackLeftSeat();
			currUser.currCredits += 2;
		}
		else if (seatIdentifier == "Back Mid Seat") {	// Back Mid Seat Reserved
			SedanITR.UnResBackMidSeat();
			currUser.currCredits += 1;
		}
		else if (seatIdentifier == "Back Right Seat") {	// Back Right Seat Reserved
			SedanITR.UnResBackRightSeat();
			currUser.currCredits += 2;
		}
	}
	else if (vehicleIdentifier == GREEN_SEDAN) {	// Green Sedan Reserved
		auto& SedanITR = allSedans[GREEN_SEDAN];

		if (seatIdentifier == "Front Seat") {	// Front Seat Reserved
			SedanITR.UnResFrontSeat();
			currUser.currCredits += 5;
		}
		else if (seatIdentifier == "Back Left Seat") {	// Back Left Seat Reserved
			SedanITR.UnResBackLeftSeat();
			currUser.currCredits += 2;
		}
		else if (seatIdentifier == "Back Mid Seat") {	// Back Mid Seat Reserved
			SedanITR.UnResBackMidSeat();
			currUser.currCredits += 1;
		}
		else if (seatIdentifier == "Back Right Seat") {	// Back Right Seat Reserved
			SedanITR.UnResBackRightSeat();
			currUser.currCredits += 2;
		}
	}

	/* Display All Vehicles */
	Display(allPickups, allCompacts, allSedans);

	/* User selects the details of their reservation */
	std::string seatChoice;
	bool properSeatSelection = false;	// Value set to true once a proper selection to the below question is made

	do {
		printf("Would you like to select your seat by category or by seat in vehicle?\n");
		printf("(seat/category): ");
		std::cin >> seatChoice;

		if (seatChoice == "category" || seatChoice == "seat") { properSeatSelection = true; }
	} while (!properSeatSelection);

	if (seatChoice == "category") {
		bool wasResFilled = false;	// Value set to true once a vehicle's seat is changed so that it will not try to fill multiple seats with the same person

		do {
			system("cls");
			int choice;
			printf("Please enter the number of credits you would like to spend on your seat (1, 2, 3, 5): ");
			std::cin >> choice;

			switch (choice) {
			case 5:
				/* Check Pickups */
				for (auto& PickupITR : allPickups) {
					if (!wasResFilled) {	// Reservation is unfilled
						if (!PickupITR.second.AllSeatCheck()) {	// Vehicle is not full
							if (PickupITR.second.FrontSeatCheck()) {	// Front Seat is available
								if (currUser.currCredits >= 5) {	// User has enough credits
									/* Updates external databases */
									PickupITR.second.ReserveFrontSeat();
									currUser.currCredits -= 5;

									/* Updates internal database */
									this->passengerName = currUser.name;
									this->seatIdentifier = "Front Seat";
									this->vehicleIdentifier = PickupITR.first;
									wasResFilled = true;
								}
							}
						}
					}
				}

				/* Check Compacts */
				for (auto& CompactITR : allCompacts) {
					if (!wasResFilled) {	// Reservation is unfilled
						if (!CompactITR.second.AllSeatCheck()) {	// Vehicle is not full
							if (CompactITR.second.FrontSeatCheck()) {	// Front Seat is available
								if (currUser.currCredits >= 5) {	// User has enough credits
									/* Updates external databases */
									CompactITR.second.ReserveFrontSeat();
									currUser.currCredits -= 5;

									/* Updates internal database */
									this->passengerName = currUser.name;
									this->seatIdentifier = "Front Seat";
									this->vehicleIdentifier = CompactITR.first;
									wasResFilled = true;
								}
							}
						}
					}
				}

				/* Check Sedans */
				for (auto& SedanITR : allSedans) {
					if (!wasResFilled) {	// Reservation is unfilled
						if (!SedanITR.second.AllSeatCheck()) {	// Vehicle is not full
							if (SedanITR.second.FrontSeatCheck()) {	// Front Seat is available
								if (currUser.currCredits >= 5) {	// User has enough credits
									/* Updates external databases */
									SedanITR.second.ReserveFrontSeat();
									currUser.currCredits -= 5;

									/* Updates internal database */
									this->passengerName = currUser.name;
									this->seatIdentifier = "Front Seat";
									this->vehicleIdentifier = SedanITR.first;
									wasResFilled = true;
								}
							}
						}
					}
				}

				break;
			case 3:
				/* Check Compacts */
				for (auto& CompactITR : allCompacts) {
					if (!wasResFilled) {	// Reservation is unfilled
						if (!CompactITR.second.AllSeatCheck()) {	// Vehicle is not full
							if (CompactITR.second.BackLeftSeatCheck() || CompactITR.second.BackRightSeatCheck()) {	// Back Left Seat or Back Right Seat is avail
								if (currUser.currCredits >= 3) {	// User has enough credits
									/* Updates external databases */
									if (CompactITR.second.BackLeftSeatCheck()) {	// Back Left Seat avail
										CompactITR.second.ReserveBackLeftSeat();
										this->seatIdentifier = "Back Left Seat";
									}
									else {	// Back Right Seat Avail
										CompactITR.second.ReserveBackRightSeat();
										this->seatIdentifier = "Back Right Seat";
									}
									currUser.currCredits -= 3;

									/* Updates internal databases */
									this->passengerName = currUser.name;
									this->vehicleIdentifier = CompactITR.first;
									wasResFilled = true;
								}
							}
						}

					}
				}

				break;
			case 2:
				/* Check Sedans */
				for (auto& SedanITR : allSedans) {
					if (!wasResFilled) {	// Reservation is unfilled
						if (!SedanITR.second.AllSeatCheck()) {	// Vehicle is not full
							if (SedanITR.second.BackLeftSeatCheck() || SedanITR.second.BackRightSeatCheck()) {	// Back Left Seat or Back Right Seat is avail
								if (currUser.currCredits >= 2) {	// User has enough credits
									/* Updates external databases */
									if (SedanITR.second.BackLeftSeatCheck()) {	// Back Left Seat avail
										SedanITR.second.ReserveBackLeftSeat();
										this->seatIdentifier = "Back Left Seat";
									}
									else {	// Back Right Seat avail
										SedanITR.second.ReserveBackRightSeat();
										this->seatIdentifier = "Back Right Seat";
									}
									currUser.currCredits -= 2;

									/* Updates internal database */
									this->passengerName = currUser.name;
									this->vehicleIdentifier = SedanITR.first;
									wasResFilled = true;
								}
							}
						}
					}
				}

				break;
			case 1:
				/* Check Sedans */
				for (auto& SedanITR : allSedans) {
					if (!wasResFilled) {	// Reservation not filled
						if (!SedanITR.second.AllSeatCheck()) {	// Vehicle is not full
							if (SedanITR.second.BackMidSeatCheck()) {	// Back Mid Seat avail
								if (currUser.currCredits >= 1) {	// User has enough credits
									/* Updates external databases */
									SedanITR.second.ReserveBackMidSeat();
									currUser.currCredits -= 1;

									/* Updates internal database */
									this->passengerName = currUser.name;
									this->seatIdentifier = "Back Mid Seat";
									this->vehicleIdentifier = SedanITR.first;
									wasResFilled = true;
								}
							}
						}
					}
				}

				break;
			default:
				printf("ERROR: Reservation was unable to be completed. Returning to category selection.\n");
				break;
			}
		} while (!wasResFilled);
	}
	else if (seatChoice == "seat") {
		bool properCarSelection = false;
		bool properSS = false;
		std::string userCar;
		std::string userSeat;

		do {	// Checks for proper car selection
			system("cls");
			std::string userCarColorSelection;
			std::string userCarClassSelection;
			printf("Please enter the name of the vehicle you would like to be seated in (ex: 'Green Sedan'): ");
			std::cin >> userCarColorSelection >> userCarClassSelection;
			userCarColorSelection.append(" ");
			userCarColorSelection.append(userCarClassSelection);
			userCar = userCarColorSelection;

			if (userCar == "Purple Pickup" || userCar == "Green Pickup" || userCar == "Black Pickup"
				|| userCar == "Red Compact" || userCar == "Blue Compact" || userCar == "Yellow Compact"
				|| userCar == "Blue Sedan" || userCar == "Black Sedan" || userCar == "Green Sedan") {

				/* Checks that the vehicle selected is empty */
				enum Vehicle_Identifiers uVI = DEFAULT;	// userVehicleIdentifier

				if (userCar == "Purple Pickup") {
					uVI = PURPLE_PICKUP;
				}
				else if (userCar == "Green Pickup") {
					uVI = GREEN_PICKUP;
				}
				else if (userCar == "Black Pickup") {
					uVI = BLACK_PICKUP;
				}
				else if (userCar == "Red Compact") {
					uVI = RED_COMPACT;
				}
				else if (userCar == "Blue Compact") {
					uVI = BLUE_COMPACT;
				}
				else if (userCar == "Yellow Compact") {
					uVI = YELLOW_COMPACT;
				}
				else if (userCar == "Blue Sedan") {
					uVI = BLUE_SEDAN;
				}
				else if (userCar == "Black Sedan") {
					uVI = BLACK_SEDAN;
				}
				else if (userCar == "Green Sedan") {
					uVI = GREEN_SEDAN;
				}

				if (uVI == PURPLE_PICKUP) {
					auto PickupITR = allPickups.at(PURPLE_PICKUP);
					if (!PickupITR.AllSeatCheck()) {	// Vehicle is not full
						properCarSelection = true;
					}
				}
				else if (uVI == GREEN_PICKUP) {
					auto PickupITR = allPickups.at(GREEN_PICKUP);
					if (!PickupITR.AllSeatCheck()) {	// Vehicle is not full
						properCarSelection = true;
					}
				}
				else if (uVI == BLACK_PICKUP) {
					auto PickupITR = allPickups.at(BLACK_PICKUP);
					if (!PickupITR.AllSeatCheck()) {	// Vehicle is not full
						properCarSelection = true;
					}
				}
				else if (uVI == RED_COMPACT) {
					auto CompactITR = allCompacts.at(RED_COMPACT);
					if (!CompactITR.AllSeatCheck()) {	// Vehicle is not full
						properCarSelection = true;
					}
				}
				else if (uVI == BLUE_COMPACT) {
					auto CompactITR = allCompacts.at(BLUE_COMPACT);
					if (!CompactITR.AllSeatCheck()) {	// Vehicle is not full
						properCarSelection = true;
					}
				}
				else if (uVI == YELLOW_COMPACT) {
					auto CompactITR = allCompacts.at(YELLOW_COMPACT);
					if (!CompactITR.AllSeatCheck()) {	// Vehicle is not full
						properCarSelection = true;
					}
				}
				else if (uVI == BLUE_SEDAN) {
					auto SedanITR = allSedans.at(BLUE_SEDAN);
					if (!SedanITR.AllSeatCheck()) {	// Vehicle is not full
						properCarSelection = true;
					}
				}
				else if (uVI == BLACK_SEDAN) {
					auto SedanITR = allSedans.at(BLACK_SEDAN);
					if (!SedanITR.AllSeatCheck()) {	// Vehicle is not full
						properCarSelection = true;
					}
				}
				else if (uVI == GREEN_SEDAN) {
					auto SedanITR = allSedans.at(GREEN_SEDAN);
					if (!SedanITR.AllSeatCheck()) {	// Vehicle is not full
						properCarSelection = true;
					}
				}
			}
		} while (!properCarSelection);

		/* Displays the selected car */
		enum Vehicle_Identifiers uVI = DEFAULT;	// userVehicleIdentifier

		if (userCar == "Purple Pickup") {
			auto PickupITR = allPickups.at(PURPLE_PICKUP);
			uVI = PURPLE_PICKUP;
			PickupITR.Display();
		}
		else if (userCar == "Green Pickup") {
			auto PickupITR = allPickups.at(GREEN_PICKUP);
			uVI = GREEN_PICKUP;
			PickupITR.Display();
		}
		else if (userCar == "Black Pickup") {
			auto PickupITR = allPickups.at(BLACK_PICKUP);
			uVI = BLACK_PICKUP;
			PickupITR.Display();
		}
		else if (userCar == "Red Compact") {
			auto CompactITR = allCompacts.at(RED_COMPACT);
			uVI = RED_COMPACT;
			CompactITR.Display();
		}
		else if (userCar == "Blue Compact") {
			auto CompactITR = allCompacts.at(BLUE_COMPACT);
			uVI = BLUE_COMPACT;
			CompactITR.Display();
		}
		else if (userCar == "Yellow Compact") {
			auto CompactITR = allCompacts.at(YELLOW_COMPACT);
			uVI = YELLOW_COMPACT;
			CompactITR.Display();
		}
		else if (userCar == "Blue Sedan") {
			auto SedanITR = allSedans.at(BLUE_SEDAN);
			uVI = BLUE_SEDAN;
			SedanITR.Display();
		}
		else if (userCar == "Black Sedan") {
			auto SedanITR = allSedans.at(BLACK_SEDAN);
			uVI = BLACK_SEDAN;
			SedanITR.Display();
		}
		else if (userCar == "Green Sedan") {
			auto SedanITR = allSedans.at(GREEN_SEDAN);
			uVI = GREEN_SEDAN;
			SedanITR.Display();
		}

		do {	// Checks for proper seat selection
			system("cls");

			/* User Selected Pickup */
			if (uVI == PURPLE_PICKUP || uVI == GREEN_PICKUP || uVI == BLACK_PICKUP) {
				printf("Automatically selecting front seat reservation for ");
				std::cout << userCar << std::endl;

				for (auto& PickupITR : allPickups) {
					if (PickupITR.first == uVI) {	// Correct Vehicle
						if (PickupITR.second.FrontSeatCheck()) {	// Front Seat avail
							if (currUser.currCredits >= 5) {
								/* Updates external databases */
								PickupITR.second.ReserveFrontSeat();
								currUser.currCredits -= 5;

								/* Updates internal database */
								this->passengerName = currUser.name;
								this->seatIdentifier = "Front Seat";
								this->vehicleIdentifier = PickupITR.first;
								properSS = true;
							}
						}
					}
				}
			}
			/* User Selected Compact */
			else if (uVI == RED_COMPACT || uVI == BLUE_COMPACT || uVI == YELLOW_COMPACT) {
				std::string userSeatRow;
				bool validAns = false;

				do {
					printf("Would you like a front seat or a back seat (Front/Back): ");
					std::cin >> userSeatRow;

					/* Sends program to proper row */
					if (userSeatRow == "Front") {
						printf("Automatically selecting front seat reservation for ");
						std::cout << userCar << std::endl;

						for (auto& CompactITR : allCompacts) {
							if (CompactITR.first == uVI) {	// Correct Vehicle
								if (CompactITR.second.FrontSeatCheck()) {	// Front Seat avail
									if (currUser.currCredits >= 5) {	// User has enough credits
										/* Updates external databases */
										CompactITR.second.ReserveFrontSeat();
										currUser.currCredits -= 5;

										/* Updates internal database */
										this->passengerName = currUser.name;
										this->seatIdentifier = "Front Seat";
										this->vehicleIdentifier = CompactITR.first;
										validAns = true;
										properSS = true;
									}
								}
							}
						}
					}
					else if (userSeatRow == "Back") {
						printf("Automatically selecting back seat reservation for ");
						std::cout << userCar << std::endl;

						for (auto& CompactITR : allCompacts) {
							if (CompactITR.first == uVI) {	// Correct Vehicle
								if (CompactITR.second.BackLeftSeatCheck() || CompactITR.second.BackRightSeatCheck()) {	// Some Back Seat avail
									if (currUser.currCredits >= 3) {	// User has enough credits
										/* Updates external databases */
										if (CompactITR.second.BackLeftSeatCheck()) {
											CompactITR.second.ReserveBackLeftSeat();
											this->seatIdentifier = "Back Left Seat";
										}
										else {
											CompactITR.second.ReserveBackRightSeat();
											this->seatIdentifier = "Back Right Seat";
										}
										currUser.currCredits -= 3;

										/* Updates internal database */
										this->passengerName = currUser.name;
										this->vehicleIdentifier = CompactITR.first;
										validAns = true;
										properSS = true;
									}
								}
							}
						}
					}
				} while (!validAns);
			}
			/* User Selected Sedan */
			else if (uVI == BLUE_SEDAN || uVI == BLACK_SEDAN || uVI == GREEN_SEDAN) {
				std::string userSeatRow;
				bool validAns = false;

				do {
					printf("Would you like a front seat, back mid seat, or back outside seat (Front/BMid/BOuter): ");
					std::cin >> userSeatRow;

					/* Sends program to proper spot */
					if (userSeatRow == "Front") {
						printf("Automatically selecting front seat reservation for ");
						std::cout << userCar << std::endl;

						for (auto& SedanITR : allSedans) {
							if (SedanITR.first == uVI) {	// Correct Vehicle
								if (SedanITR.second.FrontSeatCheck()) {	// Front Seat avail
									if (currUser.currCredits >= 5) {	// User has enough credits
										/* Updates external databases */
										SedanITR.second.ReserveFrontSeat();
										currUser.currCredits -= 5;

										/* Updates internal database */
										this->passengerName = currUser.name;
										this->seatIdentifier = "Front Seat";
										this->vehicleIdentifier = SedanITR.first;
										validAns = true;
										properSS = true;
									}
								}
							}
						}
					}
					else if (userSeatRow == "BMid") {
						printf("Automatically selecting front seat reservation for ");
						std::cout << userCar << std::endl;

						for (auto& SedanITR : allSedans) {
							if (SedanITR.first == uVI) {	// Correct Vehicle
								if (SedanITR.second.BackMidSeatCheck()) {	// Back Mid Seat avail
									if (currUser.currCredits >= 1) {	// User has enough credits
										/* Updates external databases */
										SedanITR.second.ReserveBackMidSeat();
										currUser.currCredits -= 1;

										/* Updates internal database */
										this->passengerName = currUser.name;
										this->seatIdentifier = "Back Mid Seat";
										this->vehicleIdentifier = SedanITR.first;
										validAns = true;
										properSS = true;
									}
								}
							}
						}
					}
					else if (userSeatRow == "BOuter") {
						printf("Automatically selecting front seat reservation for ");
						std::cout << userCar << std::endl;

						for (auto& SedanITR : allSedans) {
							if (SedanITR.first == uVI) {	// Correct Vehicle
								if (SedanITR.second.BackLeftSeatCheck() || SedanITR.second.BackRightSeatCheck()) {	// Some Back Outer Seat avail
									if (currUser.currCredits >= 2) {	// User has enough credits
										/* Updates external databases */
										if (SedanITR.second.BackLeftSeatCheck()) {
											SedanITR.second.ReserveBackLeftSeat();
											this->seatIdentifier = "Back Left Seat";
										}
										else {
											SedanITR.second.ReserveBackRightSeat();
											this->seatIdentifier = "Back Right Seat";
										}
										currUser.currCredits -= 2;

										/* Updates internal databases */
										this->passengerName = currUser.name;
										this->vehicleIdentifier = SedanITR.first;
										validAns = true;
										properSS = true;
									}
								}
							}
						}
					}
				} while (!validAns);
			}

		} while (!properSS);
	}

	/* Updates Player in Team */
	for (auto& playerITR : team) {
		if (currUser.name == playerITR.name) {
			playerITR.name = currUser.name;
			playerITR.currCredits = currUser.currCredits;
		}
	}

	/* Confirms Modification to User */
	printf("Reservation details updated.\n");
}
void Reservation::DeleteReservation(std::vector<Player>& team, std::map<Vehicle_Identifiers, Pickup>& allPickups,
	std::map<Vehicle_Identifiers, Compact>& allCompacts, std::map<Vehicle_Identifiers, Sedan>& allSedans, const std::string& name)
{
	/* Creates currUser */
	Player currUser("temp", 0);	// Player that holds a temporary copy of the user

	for (auto playerITR : team) {
		if (name == playerITR.name) {
			currUser.name = playerITR.name;
			currUser.currCredits = playerITR.currCredits;
			break;
		}
	}

	/* Removes Prior Reservation Details from External Databases */
	/* Prior Reservation Pickup */
	if (vehicleIdentifier == PURPLE_PICKUP) {	// Purple Pickup Reserved
		auto& PickupITR = allPickups[PURPLE_PICKUP];

		if (seatIdentifier == "Front Seat") {	// Front Seat Reserved
			PickupITR.UnResFrontSeat();
			currUser.currCredits += 5;
		}
	}
	else if (vehicleIdentifier == GREEN_PICKUP) {	// Green Pickup Reserved
		auto& PickupITR = allPickups[GREEN_PICKUP];

		if (seatIdentifier == "Front Seat") {	// Front Seat Reserved
			PickupITR.UnResFrontSeat();
			currUser.currCredits += 5;
		}
	}
	else if (vehicleIdentifier == BLACK_PICKUP) {	// Black Pickup Reserved
		auto& PickupITR = allPickups[BLACK_PICKUP];

		if (seatIdentifier == "Front Seat") {	// Front Seat Reserved
			PickupITR.UnResFrontSeat();
			currUser.currCredits += 5;
		}
	}
	/* Prior Reservation Compact */
	else if (vehicleIdentifier == RED_COMPACT) {	// Red Compact Reserved
		auto& CompactITR = allCompacts[RED_COMPACT];

		if (seatIdentifier == "Front Seat") {	// Front Seat Reserved
			CompactITR.UnResFrontSeat();
			currUser.currCredits += 5;
		}
		else if (seatIdentifier == "Back Left Seat") {	// Back Left Seat Reserved
			CompactITR.UnResBackLeftSeat();
			currUser.currCredits += 3;
		}
		else if (seatIdentifier == "Back Right Seat") {	// Back Right Seat Reserved
			CompactITR.UnResBackRightSeat();
			currUser.currCredits += 3;
		}
	}
	else if (vehicleIdentifier == BLUE_COMPACT) {	// Blue Compact Reserved
		auto& CompactITR = allCompacts[BLUE_COMPACT];

		if (seatIdentifier == "Front Seat") {	// Front Seat Reserved
			CompactITR.UnResFrontSeat();
			currUser.currCredits += 5;
		}
		else if (seatIdentifier == "Back Left Seat") {	// Back Left Seat Reserved
			CompactITR.UnResBackLeftSeat();
			currUser.currCredits += 3;
		}
		else if (seatIdentifier == "Back Right Seat") {	// Back Right Seat Reserved
			CompactITR.UnResBackRightSeat();
			currUser.currCredits += 3;
		}
	}
	else if (vehicleIdentifier == YELLOW_COMPACT) {	// Yellow Compact Reserved
		auto& CompactITR = allCompacts[YELLOW_COMPACT];

		if (seatIdentifier == "Front Seat") {	// Front Seat Reserved
			CompactITR.UnResFrontSeat();
			currUser.currCredits += 5;
		}
		else if (seatIdentifier == "Back Left Seat") {	// Back Left Seat Reserved
			CompactITR.UnResBackLeftSeat();
			currUser.currCredits += 3;
		}
		else if (seatIdentifier == "Back Right Seat") {	// Back Right Seat Reserved
			CompactITR.UnResBackRightSeat();
			currUser.currCredits += 3;
		}
	}
	/* Prior Reservation Sedan */
	else if (vehicleIdentifier == BLUE_SEDAN) {	// Blue Sedan Reserved
		auto& SedanITR = allSedans[BLUE_SEDAN];

		if (seatIdentifier == "Front Seat") {	// Front Seat Reserved
			SedanITR.UnResFrontSeat();
			currUser.currCredits += 5;
		}
		else if (seatIdentifier == "Back Left Seat") {	// Back Left Seat Reserved
			SedanITR.UnResBackLeftSeat();
			currUser.currCredits += 2;
		}
		else if (seatIdentifier == "Back Mid Seat") {	// Back Mid Seat Reserved
			SedanITR.UnResBackMidSeat();
			currUser.currCredits += 1;
		}
		else if (seatIdentifier == "Back Right Seat") {	// Back Right Seat Reserved
			SedanITR.UnResBackRightSeat();
			currUser.currCredits += 2;
		}
	}
	else if (vehicleIdentifier == BLACK_SEDAN) {	// Black Sedan Reserved
		auto& SedanITR = allSedans[BLACK_SEDAN];

		if (seatIdentifier == "Front Seat") {	// Front Seat Reserved
			SedanITR.UnResFrontSeat();
			currUser.currCredits += 5;
		}
		else if (seatIdentifier == "Back Left Seat") {	// Back Left Seat Reserved
			SedanITR.UnResBackLeftSeat();
			currUser.currCredits += 2;
		}
		else if (seatIdentifier == "Back Mid Seat") {	// Back Mid Seat Reserved
			SedanITR.UnResBackMidSeat();
			currUser.currCredits += 1;
		}
		else if (seatIdentifier == "Back Right Seat") {	// Back Right Seat Reserved
			SedanITR.UnResBackRightSeat();
			currUser.currCredits += 2;
		}
	}
	else if (vehicleIdentifier == GREEN_SEDAN) {	// Green Sedan Reserved
		auto& SedanITR = allSedans[GREEN_SEDAN];

		if (seatIdentifier == "Front Seat") {	// Front Seat Reserved
			SedanITR.UnResFrontSeat();
			currUser.currCredits += 5;
		}
		else if (seatIdentifier == "Back Left Seat") {	// Back Left Seat Reserved
			SedanITR.UnResBackLeftSeat();
			currUser.currCredits += 2;
		}
		else if (seatIdentifier == "Back Mid Seat") {	// Back Mid Seat Reserved
			SedanITR.UnResBackMidSeat();
			currUser.currCredits += 1;
		}
		else if (seatIdentifier == "Back Right Seat") {	// Back Right Seat Reserved
			SedanITR.UnResBackRightSeat();
			currUser.currCredits += 2;
		}
	}

	/* Updates Player in Team */
	for (auto& playerITR : team) {
		if (currUser.name == playerITR.name) {
			playerITR.name = currUser.name;
			playerITR.currCredits = currUser.currCredits;
		}
	}
}
/// <summary>
/// Displays all of the cars and their available seats
/// </summary>
/// <param name="allPickups">
/// Map containing the pickups
/// </param>
/// <param name="allCompacts">
/// Map containing the compacts
/// </param>
/// <param name="allSedans">
/// Map containing the sedans
/// </param>
void Reservation::Display(std::map<Vehicle_Identifiers, Pickup>& allPickups,
	std::map<Vehicle_Identifiers, Compact>& allCompacts, std::map<Vehicle_Identifiers, Sedan>& allSedans)
{
	system("cls");

	/* Displays Pickups */
	printf("Trucks\n");
	printf("--------\n");

	for (auto pickupITR : allPickups) {
		switch (pickupITR.first) {
		case PURPLE_PICKUP:
			printf("Purple Pickup:\n");
			pickupITR.second.Display();
			break;
		case GREEN_PICKUP:
			printf("Green Pickup:\n");
			pickupITR.second.Display();
			break;
		case BLACK_PICKUP:
			printf("Black Pickup:\n");
			pickupITR.second.Display();
			break;
		}

		printf("\n");
	}

	printf("\n\n");

	/* Displays Compacts */
	printf("Compacts\n");
	printf("--------\n");

	for (auto compactITR : allCompacts) {
		switch (compactITR.first) {
		case RED_COMPACT:
			printf("Red Compact:\n");
			compactITR.second.Display();
			break;
		case BLUE_COMPACT:
			printf("Blue Compact:\n");
			compactITR.second.Display();
			break;
		case YELLOW_COMPACT:
			printf("Yellow Compact:\n");
			compactITR.second.Display();
			break;
		}

		printf("\n");
	}

	printf("\n\n");

	/* Displays Sedans */
	printf("Sedans\n");
	printf("--------\n");

	for (auto sedanITR : allSedans) {
		switch (sedanITR.first) {
		case BLUE_SEDAN:
			printf("Blue Sedan:\n");
			sedanITR.second.Display();
			break;
		case BLACK_SEDAN:
			printf("Black Sedan:\n");
			sedanITR.second.Display();
			break;
		case GREEN_SEDAN:
			printf("Green Sedan:\n");
			sedanITR.second.Display();
			break;
		}

		printf("\n");
	}

	printf("\n\n");
}

Vehicle_Identifiers Reservation::ReturnVI()
{
	return vehicleIdentifier;
}
/// <summary>
/// Used only in backend
/// </summary>
/// <returns>
/// Returns the PIN
/// </returns>
int Reservation::ReturnPIN()
{
	return pinNumber;
}
/// <summary>
/// Used only in backend
/// </summary>
/// <returns>
/// Returns the Name
/// </returns>
std::string Reservation::ReturnName()
{
	return passengerName;
}
/// <summary>
/// Used only in backend
/// </summary>
/// <returns></returns>
std::string Reservation::ReturnSeatIdentifier()
{
	return seatIdentifier;
}
