/************************************************/
/* Title: Compact.cpp							*/
/* Developer: Anthony Jayson					*/
/* Description: Contains all the descriptions	*/
/* associated with the Compact class.			*/
/************************************************/
#include "Compact.h"

Compact::Compact()
{
}
/// <summary>
/// Displays vehicle information
/// </summary>
void Compact::Display()
{
	/* Checks if vehicle is full */
	if (vehicleFull) {
		printf("\t(-)   (X)\n");
		printf("\t(X)   (X)\n");
	}
	else {
		/* Front Row */
		if (frontSeatAvail) { printf("\t(-)   (5)\n"); }
		else { printf("\t(-)   (X)\n"); }

		/* Back Row */
		if (backLeftSeatAvail && backRightSeatAvail) { printf("\t(3)   (3)\n"); }
		else if (backLeftSeatAvail && !backRightSeatAvail) { printf("\t(3)   (X)\n"); }
		else if (!backLeftSeatAvail && backRightSeatAvail) { printf("\t(X)   (3)\n"); }
		else { printf("\t(X)   (X)\n"); }
	}
}
/// <summary>
/// Runs everytime a seat is adjusted. Simply checks if all the seats are taken and updates the vehicleFull value
/// </summary>
bool Compact::AllSeatCheck()
{
	if (!frontSeatAvail && !backLeftSeatAvail && !backRightSeatAvail) { vehicleFull = true; }
	else { vehicleFull = false; }

	return vehicleFull;
}
bool Compact::FrontSeatCheck()
{
	return frontSeatAvail;
}
/// <summary>
/// Sets the availability of the front seat to false
/// </summary>
void Compact::ReserveFrontSeat()
{
	frontSeatAvail = false;
	AllSeatCheck();
}
/// <summary>
/// Sets the availability of the front seat to true
/// </summary>
void Compact::UnResFrontSeat()
{
	frontSeatAvail = true;
	AllSeatCheck();
}
bool Compact::BackLeftSeatCheck()
{
	return backLeftSeatAvail;
}
/// <summary>
/// Sets the availability of the back left seat to false
/// </summary>
void Compact::ReserveBackLeftSeat()
{
	backLeftSeatAvail = false;
	AllSeatCheck();
}
/// <summary>
/// Sets the availability of the back left seat to true
/// </summary>
void Compact::UnResBackLeftSeat()
{
	backLeftSeatAvail = true;
	AllSeatCheck();
}
bool Compact::BackRightSeatCheck()
{
	return backRightSeatAvail;
}
/// <summary>
/// Sets the availability of the back right seat to false
/// </summary>
void Compact::ReserveBackRightSeat()
{
	backRightSeatAvail = false;
	AllSeatCheck();
}
/// <summary>
/// Sets the availability of the back right seat to true
/// </summary>
void Compact::UnResBackRightSeat()
{
	backRightSeatAvail = true;
	AllSeatCheck();
}
