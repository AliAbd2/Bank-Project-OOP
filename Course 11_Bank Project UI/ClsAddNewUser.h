#pragma once
#include <iostream>
#include "ClsBankUser.h"
#include "ClsScreen.h"
#include "ClsInputValidate.h"

class ClsAddNewUser : protected ClsScreen
{

	static int _SetPermissions()
	{

		int Permission = 0;

		char Give = 'n';

		cout << "\nDo you want to give the user full access? y/n ";
		cin >> Give;

		if (tolower(Give) == 'y')
		{
			return ClsBankUser::eAll;
		}
		else
		{

			cout << "\nDo you want to give the user access to clients list? y/n ";
			cin >> Give;
			if (tolower(Give) == 'y')
				Permission += ClsBankUser::eShowClientsList;

			cout << "\nDo you want to give the user access to Add new clients? y/n ";
			cin >> Give;
			if (tolower(Give) == 'y')
				Permission += ClsBankUser::eAddNewClient;

			cout << "\nDo you want to give the user access to Delete clients? y/n ";
			cin >> Give;
			if (tolower(Give) == 'y')
				Permission += ClsBankUser::eDeleteClient;

			cout << "\nDo you want to give the user access to Update Clients? y/n ";
			cin >> Give;
			if (tolower(Give) == 'y')
				Permission += ClsBankUser::eUpdateClient;

			cout << "\nDo you want to give the user access to Find Clients? y/n ";
			cin >> Give;
			if (tolower(Give) == 'y')
				Permission += ClsBankUser::eFindClient;

			cout << "\nDo you want to give the user access to Transactions menu? y/n ";
			cin >> Give;
			if (tolower(Give) == 'y')
				Permission += ClsBankUser::eTransactionsMenu;

			cout << "\nDo you want to give the user access to Manage users menu? y/n ";
			cin >> Give;
			if (tolower(Give) == 'y')
				Permission += ClsBankUser::eManageUsers;

			cout << "\nDo you want to give the user access to LogIn Register? y/n ";
			cin >> Give;
			if (tolower(Give) == 'y')
				Permission += ClsBankUser::eLogInRegister;

			cout << "\nDo you want to give the user access to Currency Exchange? y/n ";
			cin >> Give;
			if (tolower(Give) == 'y')
				Permission += ClsBankUser::eCurrencyExchange;

		}

		return Permission;

	}

	static void _ReadUserInfo(ClsBankUser& User)
	{

		cout << "\nPlease enter first name: ";
		User.FirstName = ClsInputValidate::ReadString();

		cout << "\nPlease enter last name: ";
		User.LastName = ClsInputValidate::ReadString();

		cout << "\nPlease enter email: ";
		User.Email = ClsInputValidate::ReadString();

		cout << "\nPlease enter phone: ";
		User.Phone = ClsInputValidate::ReadString();

		cout << "\nPlease enter Password: ";
		User.Password = ClsInputValidate::ReadString();

		cout << "\nPlease set Permissions: ";
		User.Permissions = _SetPermissions();

	}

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

	static void AddNewUser()
	{

		ClsScreen::_ShowHeaderScreen("\t   Add New User");

		string UserName;
		cout << "\nPlease enter User Name: ";
		UserName = ClsInputValidate::ReadString();

		while (ClsBankUser::IsUserExist(UserName))
		{

			cout << "User with this User Name is already exist, Please enter another: ";
			UserName = ClsInputValidate::ReadString();

		}

		ClsBankUser NewUser = ClsBankUser::GetAddNewObject(UserName);

		_ReadUserInfo(NewUser);

		ClsBankUser::enSaveResult SaveResult;

		SaveResult = NewUser.Save();

		switch (SaveResult)
		{
		case ClsBankUser::svFaildEmptyObject:
			cout << "\nError User was not saved because it's empty. ";
			break;
		case ClsBankUser::svSucceeded:
			cout << "\nSave succeeded." << endl;
			_PrintUser(NewUser);
			break;
		case ClsBankUser::svFailUserNameExist:
			cout << "\nError User was not saved because the User Name is already exist. ";
			break;
		}



	}

};

