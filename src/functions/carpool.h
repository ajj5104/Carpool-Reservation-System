/************************************************/
/* Title: carpool.h								*/
/* Developer: Anthony Jayson					*/
/* Description: Contains additional functions of*/
/* code to simplify other parts of the program. */
/* Mainly chunks of code that are repeated.		*/
/************************************************/
#pragma once
#include "../classes/Reservation.h"
#include <map>
#include <fstream>
#include <iostream>

/* Function Declarations */
std::string ManifestSeatTaken(std::map<int, Reservation> reservationList, const enum Vehicle_Identifiers idf, const std::string seatID);