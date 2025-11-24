#pragma once
#include <iostream>
#include <string>
#include "ClsString.h"
#include "ClsDate.h"

class ClsInputValidate
{

public:

	static bool IsNumberBetween(short Num, short From, short To)
	{

		return ((Num >= From) && (Num <= To));

	}

	static bool IsNumberBetween(int Num, int From, int To)
	{

		return ((Num >= From) && (Num <= To));

	}

	static bool IsNumberBetween(float Num, float From, float To)
	{

		return ((Num >= From) && (Num <= To));

	}

	static bool IsNumberBetween(double Num, double From, double To)
	{

		return ((Num >= From) && (Num <= To));

	}

	static string ReadString(string Message = "")
	{
		string st;

		cout << Message;
		getline(cin >> ws, st);

		return st;

	}

	static bool IsDateBetween(ClsDate Date, ClsDate Date1, ClsDate Date2)
	{

		return ClsDate::IsDateLessThanDate(Date1, Date2) ? ClsDate::ComparDate(Date, Date1) == ClsDate::EnComparDate::After && ClsDate::ComparDate(Date, Date2) == ClsDate::EnComparDate::Befor :
			ClsDate::ComparDate(Date, Date2) == ClsDate::EnComparDate::After && ClsDate::ComparDate(Date, Date1) == ClsDate::EnComparDate::Befor;

	}

	static int ReadIntNumber(string ErrorMessage = "Invalid Number, Enter again\n")
	{
		int Number;
		while (!(cin >> Number)) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << ErrorMessage;
		}
		return Number;
	}

	static int ReadIntNumberBetween(int From, int To, string ErrorMessage = "Number is not within range, Enter again:\n")
	{
		int Number = ReadIntNumber();

		while (!IsNumberBetween(Number, From, To))
		{
			cout << ErrorMessage;
			Number = ReadIntNumber();
		}
		return Number;
	}

	static float ReadFloatNumber(string ErrorMessage = "Invalid Number, Enter again\n")
	{
		float Num;

		while (!(cin >> Num))
		{
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << ErrorMessage;

		}
		return Num;
	}

	static float ReadFloatNumberBetween(float From, float To, string ErrorMessage = "Number is not within range, Enter again:\n")
	{

		float Num = ReadFloatNumber();
		while (!IsNumberBetween(Num, From, To))
		{

			cout << ErrorMessage;
			Num = ReadFloatNumber();

		}
		return Num;

	}

	static double ReadDblNumber(string ErrorMessage = "Invalid Number, Enter again\n")
	{
		double Number;
		while (!(cin >> Number)) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << ErrorMessage;
		}
		return Number;
	}

	static double ReadDblNumberBetween(double From, double To, string ErrorMessage = "Number is not within range, Enter again:\n")
	{
		double Number = ReadDblNumber();

		while (!IsNumberBetween(Number, From, To)) {
			cout << ErrorMessage;
			Number = ReadDblNumber();
		}
		return Number;
	}

	static bool IsValidDate(ClsDate Date)
	{
		return	ClsDate::IsValidDate(Date);
	}
};




