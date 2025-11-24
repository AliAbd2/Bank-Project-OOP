#pragma once
#pragma warning(disable : 4996)

#include <iostream>
#include <ctime>
#include <iomanip>
#include <vector>
#include <string>

using namespace std;

class ClsDate
{

	short _Day = 1, _Month = 1, _Year = 1900;

protected:

	static short DayIndex(ClsDate Date)
	 {

		 short a = (14 - Date.Month) / 12;

		 short y = Date.Year - a;

		 short m = Date.Month + 12 * a - 2;

		 short d = (Date.Day + y + y / 4 - y / 100 + y / 400 + 31 * m / 12) % 7;

		 return d;

	 }

	static short DayIndex(short Year, short Month, short Day)
	{

		short a = (14 - Month) / 12;

		short y = Year - a;

		short m = Month + 12 * a - 2;

		short d = (Day + y + y / 4 - y / 100 + y / 400 + 31 * m / 12) % 7;

		return d;

	}

public:

	ClsDate()
	{
		time_t t = time(0);
		tm* now = localtime(&t);
		_Year = now->tm_year + 1900;
		_Month = now->tm_mon + 1;
		_Day = now->tm_mday;;

	}

	ClsDate(short Day, short Month, short Year)
	{

		_Day = Day;
		_Month = Month;
		_Year = Year;

	}

	ClsDate(short Year, short NumberOfDays)
	{
		*this = DateFromTheNumberOfDays(Year, NumberOfDays);
	}

	ClsDate(string Date)
	{
		StringToDate(Date);

	}

	void SetDay(short Day)
	{
		_Day = Day;
	}

	short GetDay()
	{
		return _Day;
	}

	__declspec(property(get = GetDay, put = SetDay)) short Day;

	void SetMonth(short Month)
	{
		_Month = Month;
	}

	short GetMonth()
	{
		return _Month;
	}

	__declspec(property(get = GetMonth, put = SetMonth)) short Month;

	void SetYear(short Year)
	{
		_Year = Year;
	}

	short GetYear()
	{
		return _Year;
	}

	__declspec(property(get = GetYear, put = SetYear)) short Year;

	static bool IsLeapYear(ClsDate Date)
	{

		return ((Date.Year % 400) == 0 || ((Date.Year % 100) != 0 && (Date.Year % 4) == 0));

	}

	static bool IsLeapYear(short Year)
	{

		return ((Year % 400) == 0 || ((Year % 100) != 0 && (Year % 4) == 0));

	}

	bool IsLeapYear()
	{

		return IsLeapYear(*this);

	}

	static short NumberOfDaysInYear(ClsDate Date)
	{

		return IsLeapYear(Date) ? 366 : 365;

	}

	static short NumberOfDaysInYear(short Year)
	{

		return IsLeapYear(Year) ? 366 : 365;

	}

	short NumberOfDaysInYear()
	{
		return NumberOfDaysInYear(*this);
	}

	static short NumberOfHoursInYear(ClsDate Date)
	{

		return NumberOfDaysInYear(Date) * 24;

	}

	static short NumberOfHoursInYear(short Year)
	{

		return NumberOfDaysInYear(Year) * 24;

	}

	short NumberOfHoursInYear()
	{
		return NumberOfHoursInYear(*this);
	}

	static int NumberOfMinutesInYear(ClsDate Date)
	{

		return NumberOfHoursInYear(Date) * 60;

	}

	static int NumberOfMinutesInYear(short Year)
	{

		return NumberOfHoursInYear(Year) * 60;

	}

	short NumberOfMinutesInYear()
	{
		return NumberOfMinutesInYear(*this);
	}

	static int NumberOfSecondsInYear(ClsDate Date)
	{

		return NumberOfMinutesInYear(Date) * 60;

	}

	static int NumberOfSecondsInYear(short Year)
	{

		return NumberOfMinutesInYear(Year) * 60;

	}

	short NumberOfSecondsInYear()
	{
		return NumberOfSecondsInYear(*this);
	}

	static short NumberOfDaysInMonth(ClsDate Date)
	{

		short arrDays[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };

		return (IsLeapYear(Date) && Date.Month == 2) ? arrDays[Date.Month - 1] + 1 : arrDays[Date.Month - 1];

	}

	static short NumberOfDaysInMonth(short Year, short Month)
	{

		short arrDays[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };

		return (IsLeapYear(Year) && Month == 2) ? arrDays[Month - 1] + 1 : arrDays[Month - 1];

	}

	short NumberOfDaysInMonth()
	{
		return NumberOfDaysInMonth(*this);
	}

	static short NumberOfHoursInMonth(ClsDate Date)
	{

		return NumberOfDaysInMonth(Date) * 24;

	}

	static short NumberOfHoursInMonth(short Year, short Month)
	{

		return NumberOfDaysInMonth(Year, Month) * 24;

	}

	short NumberOfHoursInMonth()
	{
		return NumberOfHoursInMonth(*this);
	}

	static int NumberOfMinutesInMonth(ClsDate Date)
	{

		return NumberOfHoursInMonth(Date) * 60;

	}

	static int NumberOfMinutesInMonth(short Year, short Month)
	{

		return NumberOfHoursInMonth(Year, Month) * 60;

	}

	int NumberOfMinutesInMonth()
	{
		return NumberOfMinutesInMonth(*this);
	}

	static int NumberOfSecondsInMonth(ClsDate Date)
	{

		return NumberOfMinutesInMonth(Date) * 60;

	}

	static int NumberOfSecondsInMonth(short Year, short Month)
	{

		return NumberOfMinutesInMonth(Year, Month) * 60;

	}

	int NumberOfSecondsInMonth()
	{
		return NumberOfSecondsInMonth(*this);
	}

	static void Print(ClsDate Date)
	{

		cout << Date.Day << "/" << Date.Month << "/" << Date.Year;

	}

	static void Print(short Year, short Month, short Day)
	{

		cout << Day << "/" << Month << "/" << Year;

	}

	void Print()
	{
		Print(*this);
	}

	 static ClsDate GetSystemDate()
	{
		ClsDate Date;

		time_t t = time(0);
		tm* now = localtime(&t);
		Date.Year = now->tm_year + 1900;
		Date.Month = now->tm_mon + 1;
		Date.Day = now->tm_mday;

		return Date;

	}

	 static string GetSystemDateAsString()
	 {
		 return to_string(GetSystemDate().Year) + "/" + to_string(GetSystemDate().Month) + "/" + to_string(GetSystemDate().Day);
	 }

	 static void PrintCurrentDate()
	 {

		 time_t t = time(0);
		 tm* now = localtime(&t);
		 cout << now->tm_mday << "/" << now->tm_mon + 1 << "/" << now->tm_year + 1900;

	 }

	 static string DayName(ClsDate Date)
	 {

		 string DayNames[7] = { "Sun","Mon","Tue","Wed","Thu","Fri","Sat" };

		 return DayNames[DayIndex(Date.Year, Date.Month, Date.Day)];

	 }

	 static string DayName(short Year, short Month, short Day)
	 {

		 string DayNames[7] = { "Sun","Mon","Tue","Wed","Thu","Fri","Sat" };

		 return DayNames[DayIndex(Year, Month, Day)];

	 }

	 string DayName()
	 {
		 return DayName(*this);
	 }

	 static string GetMonthName(ClsDate Date)
	 {

		 string arrMonth[12] = { "Jan","Feb","Mar","Apr","May","Jun","Jul","Aug","Sept","oct","Nov","Dec" };

		 return arrMonth[Date.Month - 1];

	 }

	 static string GetMonthName(short Month)
	 {

		 string arrMonth[12] = { "Jan","Feb","Mar","Apr","May","Jun","Jul","Aug","Sept","oct","Nov","Dec" };

		 return arrMonth[Month - 1];

	 }

	 string GetMonthName()
	 {
		 return GetMonthName(*this);
	 }

	 static void PrintMonthCalendar(ClsDate Date)
	 {
		 string DayNames[7] = { "Sun","Mon","Tue","Wed","Thu","Fri","Sat" };

		 cout << "________________" << GetMonthName(Date) << "________________\n" << endl;
		 cout << " Sun " << " Mon " << " Tue " << " Wed " << " Thu " << " Fri " << " Sat " << endl;

		 for (short y = 0; y < DayIndex(Date.Year, Date.Month, 1); y++)
		 {

			 cout << "     ";

		 }

		 for (short x = 1; x <= NumberOfDaysInMonth(Date); x++)
		 {



			 cout << " " << setw(3) << x << " ";
			 if (DayIndex(Date.Year, Date.Month, x) == 6)
				 cout << endl;

		 }

		 cout << "\n___________________________________\n" << endl;

	 }

	 static void PrintMonthCalendar(short Year, short Month)
	 {
		 string DayNames[7] = { "Sun","Mon","Tue","Wed","Thu","Fri","Sat" };

		 cout << "________________" << GetMonthName(Month) << "________________\n" << endl;
		 cout << " Sun " << " Mon " << " Tue " << " Wed " << " Thu " << " Fri " << " Sat " << endl;

		 for (short y = 0; y < DayIndex(Year, Month, 1); y++)
		 {

			 cout << "     ";

		 }

		 for (short x = 1; x <= NumberOfDaysInMonth(Year, Month); x++)
		 {



			 cout << " " << setw(3) << x << " ";
			 if (DayIndex(Year, Month, x) == 6)
				 cout << endl;

		 }

		 cout << "\n___________________________________\n" << endl;

	 }

	 void PrintMonthCalendar()
	 {
		 PrintMonthCalendar(*this);
	 }

	 static void PrintYearCalendar(ClsDate Date)
	 {

		 cout << "\n___________________________________\n" << endl;
		 cout << "\t Calendar - " << Date.Year << endl;
		 cout << "\n___________________________________\n" << endl;

		 for (short i = 1; i <= 12; i++)
		 {

			 PrintMonthCalendar(Date.Year, i);

		 }

	 }

	 static void PrintYearCalendar(short Year)
	 {

		 cout << "\n___________________________________\n" << endl;
		 cout << "\t Calendar - " << Year << endl;
		 cout << "\n___________________________________\n" << endl;

		 for (short i = 1; i <= 12; i++)
		 {

			 PrintMonthCalendar(Year, i);

		 }

	 }

	 void PrintYearCalendar()
	 {
		 PrintYearCalendar(*this);
	 }

	 static short DaysFromBeginningOFYear(ClsDate Date)
	 {

		 short counter = 0;

		 for (short x = 1; x < Date.Month; x++)
		 {

			 counter += NumberOfDaysInMonth(Date.Year, x);

		 }

		 return counter + Date.Day;

	 }

	 static short DaysFromBeginningOFYear(short Year, short Month, short Day)
	 {

		 short counter = 0;

		 for (short x = 1; x < Month; x++)
		 {

			 counter += NumberOfDaysInMonth(Year, x);

		 }

		 return counter + Day;

	 }

	 short DaysFromBeginningOFYear()
	 {
		return DaysFromBeginningOFYear(*this);
	 }

	static ClsDate DateFromTheNumberOfDays(short Year, short NumberOfDays)
	 {
		 short Counter = 1;
		 ClsDate Date;

		 while (NumberOfDays > NumberOfDaysInMonth(Year, Counter))
		 {

			 NumberOfDays -= NumberOfDaysInMonth(Year, Counter);
			 Counter++;
		 }

		 Date.Day = NumberOfDays;
		 Date.Month = Counter;
		 Date.Year = Year;

		 return Date;

	 }

	static ClsDate AddDaysToDate(short Year, short Month, short Day, short AddedDays)
	{

		ClsDate Date;

		Date.Day = Day + AddedDays;
		Date.Month = Month;
		Date.Year = Year;

		while (Date.Day > NumberOfDaysInMonth(Date.Year, Date.Month))
		{

			Date.Day -= NumberOfDaysInMonth(Date.Year, Date.Month);
			Date.Month++;

			if (Date.Month > 12)
			{
				Date.Month -= 12;
				Date.Year++;

			}


		}

		return Date;

	}

	static ClsDate AddDaysToDate(ClsDate Date, short AddedDays)
	{

		ClsDate Date1;

		Date1.Day = Date.Day + AddedDays;
		Date1.Month = Date.Month;
		Date1.Year = Date.Year;

		while (Date1.Day > NumberOfDaysInMonth(Date1.Year, Date1.Month))
		{

			Date1.Day -= NumberOfDaysInMonth(Date1.Year, Date1.Month);
			Date1.Month++;

			if (Date1.Month > 12)
			{
				Date1.Month -= 12;
				Date1.Year++;

			}


		}

		return Date1;

	}

	void AddDaysToDate(short AddedDays)
	{
		*this = AddDaysToDate(*this, AddedDays);
	}

	 static bool IsDateLessThanDate(ClsDate Date1, ClsDate Date2)
	 {

		 return (Date2.Year > Date1.Year) ? true : (Date2.Year == Date1.Year) ? (Date2.Month > Date1.Month) ? true : (Date2.Month == Date1.Month) ? (Date2.Day > Date1.Day) : false : false;

	 }

	 bool IsDateLessThanDate(ClsDate Date)
	 {
		 return IsDateLessThanDate(*this, Date);
	 }

	static bool IsDateEqualsDate(ClsDate Date1, ClsDate Date2)
	 {

		 return (Date1.Year == Date2.Year) ? (Date1.Month == Date2.Month) ? (Date1.Day == Date2.Day) : false : false;

	 }

	bool IsDateEqualsDate(ClsDate Date)
	{
		return IsDateEqualsDate(*this, Date);
	}

	static bool IsLastDayInTheMonth(ClsDate Date)
	{

		return Date.Day == NumberOfDaysInMonth(Date.Year, Date.Month);

	}

	static bool IsLastDayInTheMonth(short Year, short Month, short Day)
	{

		return Day == NumberOfDaysInMonth(Year, Month);

	}

	bool IsLastDayInTheMonth()
	{
		return IsLastDayInTheMonth(*this);
	}

	static bool IsLastMonthInTheYear(ClsDate Date)
	{

		return Date.Month == 12;

	}

	static bool IsLastMonthInTheYear(short Month)
	{

		return Month == 12;

	}

	bool IsLastMonthInTheYear()
	{
		return IsLastMonthInTheYear(*this);
	}

	static bool IsFirstDayInTheMonth(ClsDate Date)
	{

		return Date.Day == 1;

	}

	bool IsFirstDayInTheMonth()
	{
		return IsFirstDayInTheMonth(*this);
	}

	static bool IsFirstMonthInTheYear(ClsDate Date)
	{

		return Date.Month == 1;

	}

	bool IsFirstMonthInTheYear()
	{
		return IsFirstMonthInTheYear(*this);
	}

	static ClsDate AddDay(ClsDate& Date)
	{

		if (IsLastDayInTheMonth(Date))
		{

			Date.Day = 1;
			if (IsLastMonthInTheYear(Date))
			{

				Date.Month = 1;
				Date.Year++;

			}
			else
			{

				Date.Month++;

			}

		}
		else
		{

			Date.Day++;

		}




		return Date;

	}

	static ClsDate AddDay(short& Year, short& Month, short& Day)
	{

		ClsDate Date;

		Date.Day = Day;
		Date.Month = Month;
		Date.Year = Year;

			if (IsLastDayInTheMonth(Date))
			{

				Date.Day = 1;
				if (IsLastMonthInTheYear(Date))
				{

					Date.Month = 1;
					Date.Year++;

				}
				else
				{

					Date.Month++;

				}

			}
			else
			{

				Date.Day++;

			}




		return Date;

	}

	void AddDay()
	{
	   AddDay(*this);
	}

	static short DifferenceInDays(ClsDate Date1, ClsDate Date2, bool IncludeEndDay = false)
	{

		short Days = 0;

		while (IsDateLessThanDate(Date1, Date2))
		{

			Days++;
			Date1 = AddDay(Date1);

		}

		while (!IsDateLessThanDate(Date1, Date2))
		{

			Days--;
			Date2 = AddDay(Date2);

		}

		return IncludeEndDay ? ++Days : Days;

	}

	short DifferenceInDays(ClsDate Date, bool IncludeEndDay = false)
	{
		return DifferenceInDays(*this, Date, IncludeEndDay);
	}

	short AgeInDays(ClsDate BirthDate)
	{

		ClsDate CurrentDate = GetSystemDate();

		return DifferenceInDays(BirthDate, CurrentDate, true);

	}

	static ClsDate IncreaseDateByXDays(ClsDate& Date, short NumberOfDays)
	{

		for (short x = 1; x <= NumberOfDays; x++)
		{

			Date = AddDay(Date);

		}

		return Date;

	}

	void IncreaseDateByXDays(short NumberOfDays)
	{
		IncreaseDateByXDays(*this, NumberOfDays);
	}

	static ClsDate IncreaseDateByOneWeek(ClsDate& Date)
	{

		return IncreaseDateByXDays(Date, 7);

	}

	void IncreaseDateByOneWeek()
	{
		IncreaseDateByOneWeek(*this);
	}

	static ClsDate IncreaseDateByXWeeks(ClsDate& Date, short NumberOfWeeks)
	{

		for (short x = 1; x <= NumberOfWeeks; x++)
		{

			Date = IncreaseDateByOneWeek(Date);

		}

		return Date;

	}

	void IncreaseDateByXWeeks(short NumberOfWeeks)
	{
		IncreaseDateByXWeeks(*this, NumberOfWeeks);
	}

	static ClsDate IncreaseDateByOneMonth(ClsDate& Date)
	{

		if (Date.Month == 12)
		{

			Date.Month = 1;
			Date.Year++;

		}
		else
		{

			Date.Month++;

		}

		short NumOFDaysInMonth = NumberOfDaysInMonth(Date.Year, Date.Month);

		if (Date.Day > NumOFDaysInMonth)
		{

			Date.Day = NumOFDaysInMonth;

		}

		return Date;

	}

	void IncreaseDateByOneMonth()
	{
		IncreaseDateByOneMonth(*this);
	}

	static ClsDate IncreaseDateByXMonths(ClsDate& Date, short NumberOfMonths)
	{

		for (short x = 1; x <= NumberOfMonths; x++)
		{

			Date = IncreaseDateByOneMonth(Date);

		}

		return Date;

	}

	void IncreaseDateByXMonths(short NumberOfMonths)
	{
		IncreaseDateByXMonths(*this, NumberOfMonths);
	}

	static ClsDate IncreaseDateByOneYear(ClsDate& Date)
	{



		if (Date.Month == 2 && IsLeapYear(Date.Year) && Date.Day == 29)
		{

			Date.Day = 1;
			Date.Month++;
			Date.Year++;

		}
		else
		{
			Date.Year++;
		}

		return Date;

	}

	void IncreaseDateByOneYear()
	{
		IncreaseDateByOneYear(*this);
	}

	static ClsDate IncreaseDateBYXYears(ClsDate& Date, short NumberOfYears)
	{

		for (short x = 1; x <= NumberOfYears; x++)
		{

			Date = IncreaseDateByOneYear(Date);

		}

		return Date;

	}

	void IncreaseDateBYXYears(short NumberOfYears)
	{
		IncreaseDateBYXYears(*this, NumberOfYears);
	}

	static ClsDate IncreaseDateByDecade(ClsDate& Date)
	{

		return IncreaseDateBYXYears(Date, 10);

	}

	void IncreaseDateByDecade()
	{
		IncreaseDateByDecade(*this);
	}

	static ClsDate IncreaseDateByXDecades(ClsDate& Date, short NumberOfDecades)
	{

		for (int x = 1; x >= NumberOfDecades; x++)
		{

			Date = IncreaseDateByDecade(Date);

		}

	}

	void IncreaseDateByXDecades(short NumberOfDecades)
	{
		IncreaseDateByXDecades(*this, NumberOfDecades);
	}

	static ClsDate DecreaseDateByOneDay(ClsDate& Date)
	{

		if (IsFirstDayInTheMonth(Date) && !IsFirstMonthInTheYear(Date))
		{

			Date.Month--;
			Date.Day = NumberOfDaysInMonth(Date);

		}
		else if (IsFirstDayInTheMonth(Date) && IsFirstMonthInTheYear(Date))
		{

			Date.Year--;
			Date.Month = 12;
			Date.Day = 31;

		}
		else
		{

			Date.Day--;

		}

		return Date;

	}

	void DecreaseDateByOneDay()
	{
		DecreaseDateByOneDay(*this);
	}

	static ClsDate DecreaseDateByXDays(ClsDate& Date, short NumberOfDays)
	{

		for (short x = 1; x <= NumberOfDays; x++)
		{

			Date = DecreaseDateByOneDay(Date);

		}

		return Date;

	}

	void DecreaseDateByXDays(short NumberOfDays)
	{
		DecreaseDateByXDays(*this, NumberOfDays);
	}

	static ClsDate DecreaseDateByOneWeek(ClsDate& Date)
	{

		return DecreaseDateByXDays(Date, 7);

	}

	void DecreaseDateByOneWeek()
	{
		DecreaseDateByOneWeek(*this);
	}

	static ClsDate DecreaseDateByXWeeks(ClsDate& Date, short Weeks)
	{

		for (int x = 0; x <= Weeks; x++)
		{

			Date = DecreaseDateByOneWeek(Date);

		}

		return Date;

	}

	void DecreaseDateByXWeeks(short Weeks)
	{
		DecreaseDateByXWeeks(*this, Weeks);
	}

	static ClsDate DecreaseDateByOneMonth(ClsDate& Date)
	{

		if (IsFirstMonthInTheYear(Date))
		{

			Date.Year--;
			Date.Month = 12;

		}
		else
		{

			Date.Month--;

		}

		if (Date.Day > NumberOfDaysInMonth(Date))
			Date.Day = NumberOfDaysInMonth(Date);

		return Date;

	}

	void DecreaseDateByOneMonth()
	{
		DecreaseDateByOneMonth(*this);
	}

	static ClsDate DecreaseDateByXMonths(ClsDate& Date, short Months)
	{

		for (short x = 1; x <= Months; x++)
		{

			Date = DecreaseDateByOneMonth(Date);

		}

		return Date;

	}

	void DecreaseDateByXMonths(short Months)
	{
		DecreaseDateByXMonths(*this, Months);
	}

	static ClsDate DecreaseDateByOneYear(ClsDate& Date)
	{

		Date.Year--;

		if (Date.Day > NumberOfDaysInMonth(Date))
			Date.Day = NumberOfDaysInMonth(Date);

		return Date;

	}

	void DecreaseDateByOneYear()
	{
		DecreaseDateByOneYear(*this);
	}

	static ClsDate DecreaseDateByXYears(ClsDate& Date, short Years)
	{

		for (short x = 1; x <= Years; x++)
		{

			Date = DecreaseDateByOneYear(Date);

		}

		return Date;

	}

	void DecreaseDateByXYears(short Years)
	{
		DecreaseDateByXYears(*this, Years);
	}

	static bool IsEndOfTheWeek(ClsDate Date)
	{

		return DayName(Date) == "Sat";

	}

	bool IsEndOfTheWeek()
	{
		return IsEndOfTheWeek(*this);
	}

	static bool IsWeekEnd(ClsDate Date)
	{

		return DayName(Date) == "Sat" || DayName(Date) == "Fri";

	}

	bool IsWeekEnd()
	{
		return IsWeekEnd(*this);
	}

	static bool IsBusinessDay(ClsDate Date)
	{

		return !IsWeekEnd(Date);

	}

	bool IsBusinessDay()
	{
		return IsBusinessDay(*this);
	}

	static short DaysUntilEndOfWeek(ClsDate Date)
	{

		return 7 - (DayIndex(Date) + 1);


	}

	short DaysUntilEndOfWeek()
	{
		return DaysUntilEndOfWeek(*this);
	}

	static short DaysUntilEndOfMonth(ClsDate Date)
	{

		return NumberOfDaysInMonth(Date) - Date.Day;

	}

	short DaysUntilEndOfMonth()
	{
		return DaysUntilEndOfMonth(*this);
	}

	static short DaysUntilEndOfYear(ClsDate Date)
	{

		return NumberOfDaysInYear(Date.Year) - DaysFromBeginningOFYear(Date);

	}

	short DaysUntilEndOfYear()
	{
		return DaysUntilEndOfYear(*this);
	}

	static short ActualVacationDays(ClsDate Date1, ClsDate Date2, bool IncludeEndDay = false)
	{

		short Days = 0;

		while (IsDateLessThanDate(Date1, Date2))
		{
			if (IsBusinessDay(Date1))
				Days++;

			Date1 = AddDay(Date1);

		}

		return IncludeEndDay ? ++Days : Days;

	}

	short ActualVacationDays(ClsDate Date, bool IncludeEndDay = false)
	{
		return ActualVacationDays(*this, Date, IncludeEndDay);
	}

	static ClsDate VacationReturnDate(ClsDate Date, short VacationDays)
	{

		while (VacationDays > 0)
		{


			if (IsBusinessDay(Date))
				VacationDays--;

			Date = AddDay(Date);
		}

		while (IsWeekEnd(Date))
		{

			Date = AddDay(Date);

		}

		return Date;
	}

	void VacationReturnDate(short VacationDays)
	{
		Print(VacationReturnDate(*this, VacationDays));
	}

	static bool IsDateAfterDate(ClsDate Date1, ClsDate Date2)
	{

		return (!IsDateLessThanDate(Date1, Date2)) && (!IsDateLessThanDate(Date1, Date2));

	}

	bool IsDateAfterDate(ClsDate Date)
	{
		return IsDateAfterDate(*this, Date);
	}

	static enum EnComparDate { Befor = -1, Equal = 0, After = 1 };

	static EnComparDate ComparDate(ClsDate Date1, ClsDate Date2)
	{

		return IsDateLessThanDate(Date1, Date2) ? EnComparDate::Befor : IsDateEqualsDate(Date1, Date2) ? EnComparDate::Equal : EnComparDate::After;

	}

	EnComparDate ComparDate(ClsDate Date)
	{
		return ComparDate(*this, Date);
	}

	vector <string> SplitString(string St, string Separator = "/")
	{

		vector <string> Words;
		short pos = 0;

		while ((pos = St.find(Separator)) != std::string::npos)
		{

			Words.push_back(St.substr(0, pos));
			St.erase(0, pos + Separator.length());

		}

		if (St.length() > 0)
			Words.push_back(St);

		return Words;

	}

	void StringToDate(string stDate)
	{

		ClsDate Date;
		vector <string> splitDate = SplitString(stDate);

		Date.Day = stoi(splitDate[0]);
		Date.Month = stoi(splitDate[1]);
		Date.Year = stoi(splitDate[2]);

		*this = Date;

	}

	static string DateToString(ClsDate Date)
	{

		string stDate = to_string(Date.Day) + "/" + to_string(Date.Month) + "/" + to_string(Date.Year);

		return stDate;

	}

	string DateToString()
	{
		return DateToString(*this);
	}

	static string DateFormat(ClsDate Date, string Format = "dd/mm/yyyy")
	{


		Format.replace(Format.find("yyyy"), 4, to_string(Date.Year));
		Format.replace(Format.find("mm"), 2, to_string(Date.Month));
		Format.replace(Format.find("dd"), 2, to_string(Date.Day));

		return Format;

	}

	string DateFormat(string Format = "dd/mm/yyyy")
	{

		return DateFormat(*this, Format);
		
	}

	static bool IsValidDate(ClsDate Date)
	{

		return (Date.Day > 0 && Date.Day <= NumberOfDaysInMonth(Date)) && (Date.Month > 0 && Date.Month <= 12);

	}

	bool IsValidDate()
	{
		return IsValidDate(*this);
	}

	static void SwapDate(ClsDate& Date1, ClsDate& Date2)
	{

		ClsDate Temp;
		Temp = Date1;
		Date1 = Date2;
		Date1 = Temp;


	}

	void SwapDate(ClsDate Date)
	{

		SwapDate(*this, Date);

	}

	static void GetCurrentTime()
	{

		time_t t = time(0);
		tm* N = localtime(&t);

		cout << N->tm_hour  << ":" << N->tm_min << ":" << N->tm_sec;
	}

	static string GetSystemTimeAsString()
	{
		time_t t = time(0);
		tm* N = localtime(&t);

		return to_string(N->tm_hour) + ":" + to_string(N->tm_min) + ":" + to_string(N->tm_sec);
	}

};