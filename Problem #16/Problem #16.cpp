#include <iostream>
using namespace std;

struct stDate
{
	short Year;
	short Month;
	short Day;
};

short NumberOfDaysInMonth(short Year, short Month);

stDate ReadFullDate()
{
	stDate Date;

	do
	{
		cout << "Please enter a year: ";
		cin >> Date.Year;
	} while (Date.Year < 1);

	do
	{
		cout << "Please enter a month: ";
		cin >> Date.Month;
	} while (Date.Month < 1 || Date.Month > 12);

	do
	{
		cout << "Please enter a day: ";
		cin >> Date.Day;
	} while (Date.Day < 1 || Date.Day > NumberOfDaysInMonth(Date.Year, Date.Month));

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

bool IsLastDayInMonth(stDate Date)
{
	return Date.Day == NumberOfDaysInMonth(Date.Year, Date.Month);
}

bool IsLastMonthInYear(short Month)
{
	return Month == 12;
}

stDate IncreaseDateByOneDay(stDate &Date)
{
	if (IsLastDayInMonth(Date) && IsLastMonthInYear(Date.Month)) // Last day in month & year
	{
		Date.Day = 1;
		Date.Month = 1;
		Date.Year++;
	}
	else if (IsLastDayInMonth(Date)) // Last day in month
	{
		Date.Day = 1;
		Date.Month++;
	}
	else // Normal day. not last day in month
	{
		Date.Day++;
	}

	return Date;
}

int main()
{
	stDate Date = ReadFullDate();
	IncreaseDateByOneDay(Date);

	cout << "\nDate after adding one day is: " << Date.Day << "/" << Date.Month <<
		"/" << Date.Year << endl;

	return 0;
}