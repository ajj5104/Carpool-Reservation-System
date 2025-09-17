/************************************************/
/* Title: Compact.h								*/
/* Developer: Anthony Jayson					*/
/* Description: Header File for the Compact		*/
/* vehicle type.								*/
/************************************************/
#pragma once
#include "Vehicle.h"

class Compact : public Vehicle
{
private:
	bool frontSeatAvail = true;
	bool backLeftSeatAvail = true;
	bool backRightSeatAvail = true;
public:
	Compact();
	void Display();
	bool AllSeatCheck();
	bool FrontSeatCheck();
	void ReserveFrontSeat();
	void UnResFrontSeat();
	bool BackLeftSeatCheck();
	void ReserveBackLeftSeat();
	void UnResBackLeftSeat();
	bool BackRightSeatCheck();
	void ReserveBackRightSeat();
	void UnResBackRightSeat();
};