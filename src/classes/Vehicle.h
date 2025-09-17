/************************************************/
/* Title: Vehicle.h								*/
/* Developer: Anthony Jayson					*/
/* Description: The base vehicle class that the	*/
/* vehicle types derive from.					*/
/************************************************/
#pragma once
#include <string>

enum Vehicle_Identifiers {
	PURPLE_PICKUP,
	GREEN_PICKUP,
	BLACK_PICKUP,
	RED_COMPACT,
	BLUE_COMPACT,
	YELLOW_COMPACT,
	BLUE_SEDAN,
	BLACK_SEDAN,
	GREEN_SEDAN,
	DEFAULT
};

class Vehicle
{
public:
	bool vehicleFull;
	Vehicle();
};

