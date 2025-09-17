/************************************************/
/* Title: Player.cpp							*/
/* Developer: Anthony Jayson					*/
/* Description: The constructor for Player.		*/
/************************************************/
#include "Player.h"

/// <summary>
/// Contructs the Player with their information
/// </summary>
/// <param name="uName">
/// Player Name
/// </param>
/// <param name="creds">
/// Number of Credits player has
/// </param>
Player::Player(const std::string& uName, const int& creds)
{
	name = uName;
	currCredits = creds;
	if (creds == -1) { isDriver = true; }
}