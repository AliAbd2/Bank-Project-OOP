#pragma once
#include "ClsScreen.h"
#include "ClsBankUser.h"
#include"ClsInputValidate.h"


class ClsDeleteUser : protected ClsScreen
{

	static void _PrintUser(ClsBankUser User)
	{
		cout << "\n-------------------------" << endl;
		cout << "       User Card";
		cout << "\n-------------------------" << endl;
		cout << "First Name     : " << User.FirstName << endl;
		cout << "Last Name      : " << User.LastName << endl;
		cout << "Email          : " << User.Email << endl;
		cout << "Phone          : " << User.Phone << endl;
		cout << "User Name      : " << User.UserName << endl;
		cout << "Password       : " << User.Password << endl;
		cout << "Permissions    : " << User.Permissions << endl;
		cout << "-------------------------" << endl;
	}

public:

	static void DeleteUser()
	{

		ClsScreen::_ShowHeaderScreen("\t   Delete Screen");

		string UserName;
		cout << "\nPlease enter User Name: ";
		UserName = ClsInputValidate::ReadString();

		while (!ClsBankUser::IsUserExist(UserName))
		{

			cout << "\nAccount with this User Name is not exist, Please enter another: ";
			UserName = ClsInputValidate::ReadString();

		}

		ClsBankUser User = ClsBankUser::Find(UserName);
		_PrintUser(User);

		char De = ' ';
		cout << "\nAre sure you want to delete this User? y/n ";
		cin >> De;

		if (tolower(De) == 'y')
		{

			if (User.Delete())
			{

				cout << "\nUser deleted successfully\n";

			}
			else
			{

				cout << "\nError User was not deleted\n";

			}

		}

	}

};

