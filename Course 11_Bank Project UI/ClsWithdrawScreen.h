#pragma once
#include <iostream>
#include "ClsBankClient.h"
#include "ClsScreen.h"
#include "ClsInputValidate.h"

using namespace std;

class ClsWithdrawScreen : protected ClsScreen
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

	static void ShowWithdrawScreen()
	{

		ClsScreen::_ShowHeaderScreen("\t  Withdraw screen");

		string AccountNumber;
		cout << "\nPlease enter account number: ";
		AccountNumber = ClsInputValidate::ReadString();


		while (!ClsBankClient::IsClientExist(AccountNumber))
		{

			cout << "Account with this account number [" << AccountNumber << "] is not exist, Please enter another : ";
			AccountNumber = ClsInputValidate::ReadString();

		}

		ClsBankClient Client = ClsBankClient::Find(AccountNumber);
		_PrintClient(Client);

		double Amount;

		do
		{

			cout << "\nPlease enter the Withdraw amount: ";
			Amount = ClsInputValidate::ReadDblNumber();
			if (Amount > Client.Balance)
				cout << "\nAmount exceeded the balance, You can withdraw [" << Client.Balance << "] or less.";

		} while (Amount >= Client.Balance);

		char Sure = ' ';

		cout << "\nAre your sure you want to withdraw that amount ? y/n ";
		cin >> Sure;

		if (tolower(Sure) == 'y')
		{

			Client.Withdraw(Amount);
			cout << "\nAmount withdraw successfully\n";
			cout << "The new balance is: " << Client.Balance << endl;

		}
		{

			cout << "\nOperation was cancelled";

		}



	}

};

