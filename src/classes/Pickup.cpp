/************************************************/
/* Title: Pickup.cpp							*/
/* Developer: Anthony Jayson					*/
/* Description: Contains declarations for Pickup*/
/************************************************/
#include "Pickup.h"

Pickup::Pickup()
{
}
/// <summary>
/// Displays vehicle information
/// </summary>
void Pickup::Display()
{
	if (frontSeatAvail) { printf("\t(-)   (5)\n"); }
	else { printf("\t(-)   (X)\n"); }
}
/// <summary>
/// Runs everytime a seat is adjusted. Simply checks if all the seats are taken and updates the vehicleFull value
/// </summary>
/// <returns>
/// Is the car full?
/// </returns>
bool Pickup::AllSeatCheck()
{
	if (!frontSeatAvail) { vehicleFull = true; }
	else { vehicleFull = false; }

	return vehicleFull;
}
/// <summary>
/// 
/// </summary>
/// <returns>
/// The availability of the front seat
/// </returns>
bool Pickup::FrontSeatCheck()
{
	return frontSeatAvail;
}
/// <summary>
/// Sets the availability of the front seat to false
/// </summary>
void Pickup::ReserveFrontSeat()
{
	frontSeatAvail = false;
	AllSeatCheck();
}
/// <summary>
/// Sets the availability of the front seat to true
/// </summary>
void Pickup::UnResFrontSeat()
{
	frontSeatAvail = true;
	AllSeatCheck();
}
