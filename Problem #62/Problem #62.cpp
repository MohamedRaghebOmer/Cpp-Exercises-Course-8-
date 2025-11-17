#include <iostream>
using namespace std;

int ReadDay()
{
	int DayNumber = 0;

	cout << "Enter a day: ";
	cin >> DayNumber;

	return DayNumber;
}

int ReadMonth()
{
	int MonthNumber = 0;

	cout << "Enter a Month: ";
	cin >> MonthNumber;

	return MonthNumber;
}

int ReadYear()
{
	int YearNumber = 0;

	cout << "Enter a year: ";
	cin >> YearNumber;

	return YearNumber;
}

struct stDate
{
	short Year;
	short Month;
	short Day;
};

stDate ReadFullDate()
{
	stDate Date;

	cout << "Please enter a year: ";
	cin >> Date.Year;

	cout << "Please enter a month: ";
	cin >> Date.Month;

	cout << "Please enter a day: ";
	cin >> Date.Day;

	return Date;
}

bool isLeapYear(short Year)
{
	return (Year % 400 == 0) || (Year % 4 == 0 && Year % 100 != 0);
}

short NumberOfDaysInMonth(short Year, short Month)
{
	if (Month == 2)
	{
		return isLeapYear(Year) ? 29 : 28;
	}

	short Arr31DaysMonths[7] = { 1, 3, 5, 7, 8, 10, 12 };

	for (int i = 0; i < 7; i++)
	{
		if (Arr31DaysMonths[i] == Month)
			return 31;
	}

	return 30;
}

bool IsVailedDate(stDate Date)
{
	if (Date.Year < 1)
		return false;
	else if (Date.Month > 12 || Date.Month < 1)
		return false;
	else if (Date.Day < 1 || Date.Day > NumberOfDaysInMonth(Date.Year, Date.Month))
		return false;

	return true;
}

int main()
{
	stDate Date = ReadFullDate();

	if (IsVailedDate(Date))
	{
		cout << "\nVailde Date! :-)" << endl;
	}
	else
	{
		cout << "\nInvalid Date. :-(" << endl;
	}

	return 0;
}