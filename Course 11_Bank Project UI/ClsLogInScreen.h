#pragma once
#include "Global.h"
#include "ClsMainScreen.h"
#include "ClsScreen.h"
#include "fstream"

class ClsLogInScreen : protected ClsScreen
{

	static bool _LogIn()
	{

		string UserName, Password;

		bool LongInFail = true;


		while (LongInFail && Trails > 0)
		{

			cout << setw(40) << "" << "Please enter user name: ";
			cin >> UserName;

			cout << setw(40) << "" << "Please enter password: ";
			cin >> Password;

			CurrentUser = ClsBankUser::Find(UserName, Password);

			LongInFail = CurrentUser.IsEmpty();

			

			if (LongInFail)
			{

				Trails--;
				cout << endl << setw(40) << "" << "Invalid User Name/password, you have " << Trails << " trails left.\n\n";

			}

	
		
		}

		if (Trails > 0)
		{
			CurrentUser.RegisterLogIn();
			ClsMainScreen::ShowMainMenu();
			return true;
		}
		else
		{
			cout << setw(40) << "" << "Your are locked after 3 failed trails.\n";
			return false;
		}
		
	}

public:

	static void PrintLogInScreen()
	{
		system("cls");
		ClsScreen::_ShowHeaderScreen("\t   Log In Screen");
		_LogIn();
	}

};

