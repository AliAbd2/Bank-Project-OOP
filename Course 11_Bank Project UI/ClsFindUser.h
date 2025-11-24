#pragma once
#include "ClsBankUser.h"
#include "ClsInputValidate.h"
#include "ClsScreen.h"

class ClsFindUser : protected ClsScreen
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

	static void FindUser()
	{

		ClsScreen::_ShowHeaderScreen("\t    Find User");

		string UserName;

		cout << "\nPlease enter User Name: ";
		UserName = ClsInputValidate::ReadString();

		while (!ClsBankUser::IsUserExist(UserName))
		{

			cout << "\nUser with this User Name is not exist, Please enter another: ";
			UserName = ClsInputValidate::ReadString();

		}

		ClsBankUser User = ClsBankUser::Find(UserName);

		if (User.IsEmpty())
		{

			cout << "\nUser was not found.";

		}
		else
		{

			cout << "\nUser was found.";
			_PrintUser(User);

		}

	}

};

