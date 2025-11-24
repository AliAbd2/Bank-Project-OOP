#pragma once
#include <iostream>
#include "ClsBankUser.h"
#include "ClsScreen.h"

class ClsUsesList : protected ClsScreen
{

	static void _PrintUserLine(ClsBankUser User)
	{
		cout << "     " << left << "|" << setw(15) << User.UserName << "|" << setw(20) << User.FullName() << "|" << setw(30) << User.Email << "|"
			<< setw(20) << User.Phone << "|" << setw(12) << User.Password << "|" << setw(12) << User.Permissions << endl;
	}

public:

	static void PrintUsersList()
	{
		vector < ClsBankUser> Users = ClsBankUser::GetUsersList();

		string Title, Subtitle;

		Title = "\t   Users List";
		Subtitle = "\t   (" + to_string(Users.size()) + ") User(s)";

		ClsScreen::_ShowHeaderScreen(Title, Subtitle);

		cout << "     ---------------------------------------------------------------------------------------------------------------" << endl;
		cout << "     " << left << "|" << setw(15) << "User Name" << "|" << setw(20) << "Full Name" << "|" << setw(30) << "Email" << "|"
			<< setw(20) << "phone" << "|" << setw(12) << "Password" << "|" << setw(12) << "Permissions" << endl;
		cout << "     ---------------------------------------------------------------------------------------------------------------" << endl;

		if (Users.size() == 0)
		{
			cout << "     There are zero Users in the system." << endl;
		}
		else
		{

			for (ClsBankUser User : Users)
			{
				_PrintUserLine(User);
			}

		}
		cout << "     ---------------------------------------------------------------------------------------------------------------" << endl;

	}

};

