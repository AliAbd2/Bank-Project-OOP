#pragma once
#include "ClsScreen.h"


class ClsLogInRegister : protected ClsScreen
{

	static void _PrintRegisterLine(ClsBankUser::StLoginRegister Record)
	{

		cout << "     " << left << "|" << setw(35) << Record.Date << "|" << setw(25) << Record.UserName << "|" << setw(25) << Record.Password << "|"
			<< setw(25) << Record.Permissions << endl;
	}

public:

	static void PrintLogInRegisterScreen()
	{

		if (ClsScreen::AccessDenied(ClsBankUser::eLogInRegister))
		{
			return;
		}

		vector <ClsBankUser::StLoginRegister> Records = ClsBankUser::ReadRegisterLogInFromFile();

		string Title, Subtitle;

		Title = "\t   LogIn Register ";
		Subtitle = "\t   (" + to_string(Records.size()) + ") Record(s)";

		ClsScreen::_ShowHeaderScreen(Title, Subtitle);

		cout << "     ---------------------------------------------------------------------------------------------------------------" << endl;
		cout << "     " << left << "|" << setw(35) << "Date-Time" << "|" << setw(25) << "UserName"<< "|" << setw(25) << "Password" << "|"
			<< setw(25) << "Permissions" << endl;
		cout << "     ---------------------------------------------------------------------------------------------------------------" << endl;

		if (Records.size() == 0)
		{
			cout << "     There are zero Records in the system." << endl;
		}
		else
		{

			for (ClsBankUser::StLoginRegister Record : Records)
			{
				_PrintRegisterLine(Record);
			}

		}
		cout << "     ---------------------------------------------------------------------------------------------------------------" << endl;

	}


};

