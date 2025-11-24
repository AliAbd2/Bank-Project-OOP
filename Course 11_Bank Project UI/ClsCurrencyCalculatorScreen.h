#pragma once
#include "ClsScreen.h"
#include "Clscurrency.h"
#include "ClsInputValidate.h"

class ClsCurrencyCalculatorScreen : protected ClsScreen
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

	static void CurrencyCalculatorScreen()
	{

		ClsScreen::_ShowHeaderScreen("    Currency calculator screen");

		cout << "Please enter the currency code to exchange from: ";
		string CurrencyCode = ClsInputValidate::ReadString();

		while (!ClsCurrency::IsCurrencyExist(CurrencyCode))
		{

			cout << "Currency isn't exist, Please enter another: ";
			CurrencyCode = ClsInputValidate::ReadString();

		}

		ClsCurrency ExchangeFrom = ClsCurrency::FindByCurrencyCode(CurrencyCode);
		_PrintCurrencyCard(ExchangeFrom);

		cout << "Please enter the currency code to exchange to: ";
		CurrencyCode = ClsInputValidate::ReadString();

		while (!ClsCurrency::IsCurrencyExist(CurrencyCode))
		{

			cout << "Currency isn't exist, Please enter another: ";
			CurrencyCode = ClsInputValidate::ReadString();

		}

		ClsCurrency ExchangeTo = ClsCurrency::FindByCurrencyCode(CurrencyCode);
		_PrintCurrencyCard(ExchangeTo);


		cout << "Please enter the exchange amount: ";
		double Amount = ClsInputValidate::ReadFloatNumber();

		cout << "\n" << Amount << " " << ExchangeFrom.CurrencyCode() << " = " << ClsCurrency::Exchange(Amount, ExchangeFrom, ExchangeTo) << " " << ExchangeTo.CurrencyCode() << "\n";


	}

};

