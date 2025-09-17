/************************************************/
/* Title: Sedan.h								*/
/* Developer: Anthony Jayson					*/
/* Description: Header file for the Sedan		*/
/* vehicle class.								*/
/************************************************/
#pragma once
#include "Vehicle.h"

class Sedan : public Vehicle
{
private:
	bool frontSeatAvail = true;
	bool backLeftSeatAvail = true;
	bool backMidSeatAvail = true;
	bool backRightSeatAvail = true;
public:
	Sedan();
	void Display();
	bool AllSeatCheck();
	bool FrontSeatCheck();
	void ReserveFrontSeat();
	void UnResFrontSeat();
	bool BackLeftSeatCheck();
	void ReserveBackLeftSeat();
	void UnResBackLeftSeat();
	bool BackMidSeatCheck();
	void ReserveBackMidSeat();
	void UnResBackMidSeat();
	bool BackRightSeatCheck();
	void ReserveBackRightSeat();
	void UnResBackRightSeat();
};