/************************************************/
/* Title: Reservation.h							*/
/* Developer: Anthony Jayson					*/
/* Description: Header file for the reservation	*/
/* (this is the big one)						*/
/************************************************/
#pragma once
#include "Player.h"
#include "Pickup.h"
#include "Compact.h"
#include "Sedan.h"
#include <string>
#include <vector>
#include <map>

class Reservation
{
private:
	std::string passengerName;	// Stores the name of the passenger that has the reservation
	int pinNumber;	// Stores the PIN number associated with the reservation
	enum Vehicle_Identifiers vehicleIdentifier;	// Stores a number 0-8 that corresponds with a vehicle
	std::string seatIdentifier;	// Stores an identifier for which seat the reservation is for
public:
	Reservation();
	Reservation(std::vector<Player>& team, std::map<Vehicle_Identifiers, Pickup>& allPickups,
		std::map<Vehicle_Identifiers, Compact>& allCompacts, std::map<Vehicle_Identifiers, Sedan>& allSedans);	// Will likely become create function
	void ModifyReservation(std::vector<Player>& team, std::map<Vehicle_Identifiers, Pickup>& allPickups,
		std::map<Vehicle_Identifiers, Compact>& allCompacts, std::map<Vehicle_Identifiers, Sedan>& allSedans,
		const std::string& name);	// Member function to let user modify their reservation
	void DeleteReservation(std::vector<Player>& team, std::map<Vehicle_Identifiers, Pickup>& allPickups,
		std::map<Vehicle_Identifiers, Compact>& allCompacts, std::map<Vehicle_Identifiers, Sedan>& allSedans,
		const std::string& name);	// Member function to update external databases before reservation is deleted
	void Display(std::map<Vehicle_Identifiers, Pickup>& allPickups,
		std::map<Vehicle_Identifiers, Compact>& allCompacts, std::map<Vehicle_Identifiers, Sedan>& allSedans);	// Displays the seat assignment diagram

	/* Value Return Functions */
	enum Vehicle_Identifiers ReturnVI();	// Returns the vehicle identifier
	int ReturnPIN();	// Returns the PIN (Used only on backend, should never display to user)
	std::string ReturnName();	// Returns the name (Used only on backend, should never display to user)
	std::string ReturnSeatIdentifier();	// Returns the seat identifier (Used only on backend)
};