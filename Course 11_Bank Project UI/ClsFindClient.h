#pragma once
#include <iostream>
#include "ClsBankClient.h"
#include "ClsScreen.h"

using namespace std;

class ClsFindClient : protected ClsScreen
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

	static void FindClient()
	{

		if (ClsScreen::AccessDenied(ClsBankUser::enPermissions::eFindClient))
		{
			return;
		}

		ClsScreen::_ShowHeaderScreen("\t    Find Client");

		string AccountNumber;

		cout << "\nPlease enter account number: ";
		AccountNumber = ClsInputValidate::ReadString();

		while (!ClsBankClient::IsClientExist(AccountNumber))
		{

			cout << "\nAccount with this account number is not exist, Please enter another: ";
			AccountNumber = ClsInputValidate::ReadString();

		}

		ClsBankClient Client = ClsBankClient::Find(AccountNumber);

		if (Client.IsEmpty())
		{

			cout << "\nClient was not found.";

		}
		else
		{

			cout << "\nClient was found.";
			_PrintClient(Client);

		}

	}


};

