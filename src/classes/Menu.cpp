/************************************************/
/* Title: Menu.cpp								*/
/* Developer: Anthony Jayson					*/
/* Description: Contains declarations for Menu	*/
/************************************************/
#include "Menu.h"

/// <summary>
/// Displays the menu for the main, might want to just have this be a call to a function, cause having it in the constructor would
/// require me to initiate a new menu object each instance I want to load the menu.
/// </summary>
Menu::Menu()
{
	
}
/// <summary>
/// Prints the menu
/// </summary>
void Menu::PrintMenu()
{
	printf("Create Reservation: After verifying your identity, you will be able to select an available seat to reserve. Provides a three digit PIN number for the user to access their reservation details.\n");
	printf("Modify Reservation: After verifying your identity and PIN, you will be able to change your reservation seat to a different available seat.\n");
	printf("Delete Reservation: After verifying your identity and PIN, you will be able to delete your reservation.\n");
	printf("Display Vehicles: Displays a diagram of all vehicles and their seat information.\n");
	printf("Reservations List: [SYSTEM ADMIN ONLY] Prints a complete passenger list for all vehicles.\n");
	printf("Print Vehicle Info: Prints the vehicle information for a specific vehicle selected by the user.\n");
	printf("\nPlease select an option: ");
}