/************************************************/
/* Title: Sedan.cpp								*/
/* Developer: Anthony Jayson					*/
/* Description: Contains declarations for Sedan	*/
/************************************************/
#include "Sedan.h"

Sedan::Sedan()
{
}
/// <summary>
/// Displays vehicle information
/// </summary>
void Sedan::Display()
{
	/* Checks if vehicle is full */
	if (vehicleFull) {
		printf("\t(-)   (X)\n");
		printf("\t(X)(X)(X)\n");
	}
	else {
		/* Front Row */
		if (frontSeatAvail) { printf("\t(-)   (5)\n"); }
		else { printf("\t(-)   (X)\n"); }

		/* Back Row */
		if (backLeftSeatAvail && backMidSeatAvail && backRightSeatAvail) { printf("\t(2)(1)(2)\n"); }
		else if (!backLeftSeatAvail && backMidSeatAvail && backRightSeatAvail) { printf("\t(X)(1)(2)\n"); }
		else if (backLeftSeatAvail && !backMidSeatAvail && backRightSeatAvail) { printf("\t(2)(X)(2)\n"); }
		else if (backLeftSeatAvail && backMidSeatAvail && !backRightSeatAvail) { printf("\t(2)(1)(X)\n"); }
		else if (!backLeftSeatAvail && !backMidSeatAvail && backRightSeatAvail) { printf("\t(X)(X)(2)\n"); }
		else if (backLeftSeatAvail && !backMidSeatAvail && !backRightSeatAvail) { printf("\t(2)(X)(X)\n"); }
		else { printf("\t(X)(X)(X)\n"); }
	}
}
/// <summary>
/// Runs everytime a seat is adjusted. Simply checks if all the seats are taken and updates the vehicleFull value
/// </summary>
bool Sedan::AllSeatCheck()
{
	if (!frontSeatAvail && !backLeftSeatAvail && !backMidSeatAvail && !backRightSeatAvail) { vehicleFull = true; }
	else { vehicleFull = false; }

	return vehicleFull;
}
bool Sedan::FrontSeatCheck()
{
	return frontSeatAvail;
}
/// <summary>
/// Sets availability of the front seat to false
/// </summary>
void Sedan::ReserveFrontSeat()
{
	frontSeatAvail = false;
	AllSeatCheck();
}
/// <summary>
/// Sets availability of front seat to true
/// </summary>
void Sedan::UnResFrontSeat()
{
	frontSeatAvail = true;
	AllSeatCheck();
}
bool Sedan::BackLeftSeatCheck()
{
	return backLeftSeatAvail;
}
/// <summary>
/// Sets availability of back left seat to false
/// </summary>
void Sedan::ReserveBackLeftSeat()
{
	backLeftSeatAvail = false;
	AllSeatCheck();
}
/// <summary>
/// Sets availability of back left seat to true
/// </summary>
void Sedan::UnResBackLeftSeat()
{
	backLeftSeatAvail = true;
	AllSeatCheck();
}
bool Sedan::BackMidSeatCheck()
{
	return backMidSeatAvail;
}
/// <summary>
/// Sets availability of back mid seat to false
/// </summary>
void Sedan::ReserveBackMidSeat()
{
	backMidSeatAvail = false;
	AllSeatCheck();
}
/// <summary>
/// Sets availability of back mid seat to true
/// </summary>
void Sedan::UnResBackMidSeat()
{
	backMidSeatAvail = true;
	AllSeatCheck();
}
bool Sedan::BackRightSeatCheck()
{
	return backRightSeatAvail;
}
/// <summary>
/// Sets availability of back right seat to false
/// </summary>
void Sedan::ReserveBackRightSeat()
{
	backRightSeatAvail = false;
	AllSeatCheck();
}
/// <summary>
/// Sets availability of back right seat to true
/// </summary>
void Sedan::UnResBackRightSeat()
{
	backRightSeatAvail = true;
	AllSeatCheck();
}
