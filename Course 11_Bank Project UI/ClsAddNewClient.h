#pragma once
#include <iostream>
#include <iomanip>
#include "ClsBankClient.h"
#include "ClsScreen.h"

using namespace std;

class ClsAddNewClient : protected ClsScreen
{

	static void _ReadClientInfo(ClsBankClient& Client)
	{

		cout << "\nPlease enter first name: ";
		Client.FirstName = ClsInputValidate::ReadString();

		cout << "\nPlease enter last name: ";
		Client.LastName = ClsInputValidate::ReadString();

		cout << "\nPlease enter email: ";
		Client.Email = ClsInputValidate::ReadString();

		cout << "\nPlease enter phone: ";
		Client.Phone = ClsInputValidate::ReadString();

		cout << "\nPlease enter pin code: ";
		Client.PinCode = ClsInputValidate::ReadString();

		cout << "\nPlease enter balance: ";
		Client.Balance = ClsInputValidate::ReadFloatNumber();

	}

	static void _PrintClient(ClsBankClient Client)
	{
		cout << "\n-------------------------" << endl;
		cout << "       Client Card";
		cout << "\n-------------------------" << endl;
		cout << "First Name     : " << Client.FirstName << endl;
		cout << "Last Name      : " << Client.LastName << endl;
		cout << "Email          : " << Client.Email << endl;
		cout << "Phone          : " << Client.Phone << endl;
		cout << "Account Number : " << Client.AccountNumber() << endl;
		cout << "PinCode        : " << Client.PinCode << endl;
		cout << "Balance        : " << Client.Balance << endl;
		cout << "-------------------------" << endl;

	}

public:

	static void AddNewClient()
	{

		if (ClsScreen::AccessDenied(ClsBankUser::enPermissions::eAddNewClient))
		{
			return;
		}

		ClsScreen::_ShowHeaderScreen("\t   Add New Client");

		string AccountNumber;
		cout << "\nPlease enter account number: ";
		AccountNumber = ClsInputValidate::ReadString();

		while (ClsBankClient::IsClientExist(AccountNumber))
		{

			cout << "Account with this account number is already exist, Please enter another: ";
			AccountNumber = ClsInputValidate::ReadString();

		}

		ClsBankClient NewClient = ClsBankClient::GetAddNewObject(AccountNumber);

		_ReadClientInfo(NewClient);

		ClsBankClient::enSaveResult SaveResult;

		SaveResult = NewClient.Save();

		switch (SaveResult)
		{
		case ClsBankClient::svFaildEmptyObject:
			cout << "\nError account was not succeeded because it's empty. ";
			break;
		case ClsBankClient::svSucceeded:
			cout << "\nSave succeeded." << endl;
			_PrintClient(NewClient);
			break;
		case ClsBankClient::svFailAccountNumberExist:
			cout << "\nError account was not succeeded because the account number is already exist. ";
			break;
		}



	}

};

