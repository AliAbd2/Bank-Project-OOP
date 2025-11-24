#pragma once
#include <iostream>
#include <iomanip>
#include "ClsBankUser.h"
#include "ClsDate.h"

using namespace std;

class ClsScreen
{

protected:

	static void _ShowHeaderScreen(string Title, string Subtitle = "")
	{

		cout << setw(40) << "" << "__________________________________\n";
		cout << setw(40) << "" << Title << endl;
		if (Subtitle != "")
			cout << setw(40) << "" << Subtitle << endl;
		cout << setw(40) << "" << "__________________________________\n";
		cout << endl;
		cout << setw(51) << "" << "User: " << CurrentUser.UserName << endl;
		cout << setw(51) << "" << "Date:";
		ClsDate::PrintCurrentDate();
		cout << endl << endl;

	}

	static bool AccessDenied(ClsBankUser::enPermissions Permission)
	{
		if (!(CurrentUser.IsHaveAccess(Permission)))
		{
			system("cls");
			cout << setw(40) << "" << "________________________________________\n";
			cout << setw(40) << "" << "Access denied! please contact your admin\n";
			cout << setw(40) << "" << "________________________________________\n";
			return true;
		}
		else
		{
			return false;
		}
	}

};

