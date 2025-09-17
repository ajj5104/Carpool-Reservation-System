/************************************************/
/* Title: Player.h								*/
/* Developer: Anthony Jayson					*/
/* Description: Header File for Player; the		*/
/* "team member" class.							*/
/************************************************/
#pragma once
#include <string>

class Player
{
public:
	std::string name;
	int currCredits;	// Stores the remaining number of credits a player has
	bool isDriver = false;
	Player(const std::string& uName, const int& creds);
};