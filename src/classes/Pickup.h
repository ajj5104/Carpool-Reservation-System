/************************************************/
/* Title: Pickup.h								*/
/* Developer: Anthony Jayson					*/
/* Description: Header File for the Pickup		*/
/* vehicle type.								*/
/************************************************/
#pragma once
#include "Vehicle.h"

class Pickup : public Vehicle
{
private:
	bool frontSeatAvail = true;	// Indicates whether the front seat is available
public:
	Pickup();
	void Display();
	bool AllSeatCheck();
	bool FrontSeatCheck();
	void ReserveFrontSeat();
	void UnResFrontSeat();
};