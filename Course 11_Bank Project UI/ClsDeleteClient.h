#pragma once
#include <iostream>
#include "ClsBankClient.h"
#include "ClsScreen.h"

class ClsDeleteClient : protected ClsScreen
{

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

	static void DeleteClient()
	{

		if (ClsScreen::AccessDenied(ClsBankUser::enPermissions::eDeleteClient))
		{
			return;
		}

		ClsScreen::_ShowHeaderScreen("\t   Delete Screen");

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

		char De = ' ';
		cout << "\nAre sure you want to delete this client? y/n ";
		cin >> De;

		if (tolower(De) == 'y')
		{

			if (Client.Delete())
			{

				cout << "\nclient deleted successfully\n";

			}
			else
			{

				cout << "\nError client was not deleted\n";

			}

		}

	}

};

