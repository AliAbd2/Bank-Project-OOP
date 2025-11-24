#pragma once
#include <iostream>
#include "ClsScreen.h"
#include "ClsBankClient.h"

class ClsUpdateClientScreen : protected ClsScreen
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

	static void UpdateClient()
	{

		if (ClsScreen::AccessDenied(ClsBankUser::enPermissions::eUpdateClient))
		{
			return;
		}

		ClsScreen::_ShowHeaderScreen("\t   Update Client");

		string AccountNumber;

		cout << "\nPlease enter account number: ";
		AccountNumber = ClsInputValidate::ReadString();

		while (!ClsBankClient::IsClientExist(AccountNumber))
		{

			cout << "\nAccount with this account number is not exist, Please enter another: ";
			AccountNumber = ClsInputValidate::ReadString();

		}

		ClsBankClient Client = ClsBankClient::Find(AccountNumber);
		_PrintClient(Client);

		

		char Up = ' ';
		cout << "\nAre sure you want to Update this client? y/n ";
		cin >> Up;

		if (tolower(Up) == 'y')
		{

			cout << "\n\nUpdating info: ";
			cout << "\n__________________" << endl;

			_ReadClientInfo(Client);

			ClsBankClient::enSaveResult SaveResult;

			SaveResult = Client.Save();

			switch (SaveResult)
			{
			case ClsBankClient::svFaildEmptyObject:
				cout << "\nError account was not succeeded because it's empty. ";
				break;
			case ClsBankClient::svSucceeded:
				cout << "\nSave succeeded." << endl;
				_PrintClient(Client);
				break;
			}
		}
		else
		{

			cout << "\nError client was not updated\n";

		}



	}

};

