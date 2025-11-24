#pragma once
#include "Clscurrency.h"
#include "ClsScreen.h"
#include "ClsInputValidate.h"

class ClsUpdateCurrencyRateScreen : protected ClsScreen
{

	static void _PrintCurrencyCard(ClsCurrency Currency)
	{

		cout << "\n-------------------------\n";
		cout << "       Currency Card";
		cout << "\n-------------------------\n";
		cout << "First Name     : " << Currency.CountryName();
		cout << "\nLast Name      : " << Currency.CurrencyCode();
		cout << "\nEmail          : " << Currency.CurrencyName();
		cout << "\nPhone          : " << Currency.Rate();
		cout << "\n-------------------------\n";

	}
	
public:

	static void UpdateCurrencyRateScreen()
	{

		ClsScreen::_ShowHeaderScreen("     Update Currency Rate screen");

		cout << "Please enter currency code: ";
		string CurrencyCode = ClsInputValidate::ReadString();

		if (ClsCurrency::IsCurrencyExist(CurrencyCode))
		{
		
			ClsCurrency Currency = ClsCurrency::FindByCurrencyCode(CurrencyCode);

			_PrintCurrencyCard(Currency);

			char Sure = 'y';

			cout << "Are sure you want to update Currency rate? y/n";
			cin >> Sure;

			if (tolower(Sure) == 'y')
			{
				cout << "Please enter the new rate: ";
				float NewRate = ClsInputValidate::ReadDblNumber();

				Currency.UpdateRate(NewRate);
				_PrintCurrencyCard(Currency);

			}
			else
			{
				cout << "\nUpdate rate canceled. ";
			}
			
		}
		else
		{
			cout << "\nCurrency is not found.";
		}
		
	}

};

