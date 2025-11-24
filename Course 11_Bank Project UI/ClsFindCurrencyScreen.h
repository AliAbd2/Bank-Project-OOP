#pragma once
#include "Clscurrency.h"
#include "ClsScreen.h"
#include "ClsInputValidate.h"

class ClsFindCurrencyScreen : protected ClsScreen
{

	static void _PrintCurrencyCard(ClsCurrency Currency)
	{

		cout << "\n-------------------------\n";
		cout << "       User Card";
		cout << "\n-------------------------\n";
		cout << "First Name     : " << Currency.CountryName();
		cout << "\nLast Name      : " << Currency.CurrencyCode();
		cout << "\nEmail          : " << Currency.CurrencyName();
		cout << "\nPhone          : " << Currency.Rate();
		cout << "\n-------------------------\n";

	}

public:

	static void FindCurrencyScreen()
	{

		ClsScreen::_ShowHeaderScreen("       Find Currency screen");

		cout << "\nFind by: [1] Currency Code or [2] Country Name :";
		int Choice = ClsInputValidate::ReadIntNumberBetween(1, 2, "Invalid choice, Please enter again");

		if (Choice == 1)
		{
			cout << "Please enter Currency Code: ";
			string CurrencyCode = ClsInputValidate::ReadString();
			ClsCurrency Currency = ClsCurrency::FindByCurrencyCode(CurrencyCode);
			if (!Currency.IsEmpty())
			{
				_PrintCurrencyCard(Currency);
			}
			else
			{
				cout << "\nCurrency is not exist.\n";
			}

		}
		else
		{
			cout << "Please enter Country Name: ";
			string CountryName = ClsInputValidate::ReadString();
			ClsCurrency Currency = ClsCurrency::FindByCountryName(CountryName);
			if (!Currency.IsEmpty())
			{
				_PrintCurrencyCard(Currency);
			}
			else
			{
				cout << "\nCurrency is not exist.\n";
			}
		}



	}

};

