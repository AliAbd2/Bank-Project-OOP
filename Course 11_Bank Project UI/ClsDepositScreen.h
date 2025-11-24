#pragma once
#include <iostream>
#include "ClsScreen.h"
#include "ClsBankClient.h"
#include "ClsInputValidate.h"
#include <string>


class ClsDepositScreen : protected ClsScreen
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

	static void ShowDepositScreen()
	{

		ClsScreen::_ShowHeaderScreen("\t  Deposit screen");

		string AccountNumber;
		cout << "\nPlease enter account number: ";
		AccountNumber = ClsInputValidate::ReadString();


		while (!ClsBankClient::IsClientExist(AccountNumber))
		{

			cout << "Account with this account number [" <<AccountNumber <<"] is not exist, Please enter another : ";
			AccountNumber = ClsInputValidate::ReadString();

		}

		ClsBankClient Client = ClsBankClient::Find(AccountNumber);
		_PrintClient(Client);

		double Amount;

		cout << "Please enter the deposit amount: ";
		Amount = ClsInputValidate::ReadDblNumberBetween(1, 9999999999999, "Please enter a positive number.");

		char Sure = ' ';

		cout << "Are your sure you want to deposit that amount ? y/n ";
		cin >> Sure;

		if (tolower(Sure) == 'y')
		{

			Client.Deposit(Amount);
			cout << "\nAmount deposit successfully\n";
			cout << "The new balance is: " << Client.Balance << endl;

		}
		{

			cout << "\nOperation was cancelled";

		}



	}

};

