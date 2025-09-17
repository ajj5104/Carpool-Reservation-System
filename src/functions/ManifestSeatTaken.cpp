/************************************************/
/* Title: ManifestSeatTaken.cpp					*/
/* Developer: Anthony Jayson					*/
/* Description: Simple function that reduced the*/
/* project by 200 lines.						*/
/************************************************/
#include "carpool.h"

std::string ManifestSeatTaken(std::map<int, Reservation> reservationList, const enum Vehicle_Identifiers idf, const std::string seatID) {
	std::string formattedLine;
	
	for (auto& ResITR : reservationList) {
		int i = 0;

		if (ResITR.second.ReturnVI() == idf) {	// Reservation is for proper vehicle
			if (ResITR.second.ReturnSeatIdentifier() == seatID) {	// Reservation is for proper seat
				formattedLine.append("\t");
				formattedLine.append(seatID);
				formattedLine.append(": ");
				formattedLine.append(ResITR.second.ReturnName());
				formattedLine.append("\n");
			}
		}
	}

	return formattedLine;
}