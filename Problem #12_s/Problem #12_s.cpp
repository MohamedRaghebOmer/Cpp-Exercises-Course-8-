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

int ReadDaysToAdd()
{
	int DaysToAdd = 0;

	do
	{
		cout << "\nHow meny days do you want to add: ";
		cin >> DaysToAdd;
	} while (DaysToAdd < 0);

	return DaysToAdd;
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

short CountDaysFromStartOfYear(short Day, short Month, short Year)
{
	short TotalDays = 0;

	for (int i = 1; i < Month; i++)
	{
		TotalDays += NumberOfDaysInMonth(Year, i);
	}

	return TotalDays + Day;
}

stDate AddDaysToDate(int DaysToAdd, stDate Date)
{
	int RemainingDays = DaysToAdd +
		CountDaysFromStartOfYear(Date.Day, Date.Month, Date.Year);
	short CurrentMonthDays = NumberOfDaysInMonth(Date.Year, Date.Month);
	
	while (RemainingDays > CurrentMonthDays)
	{
		CurrentMonthDays = NumberOfDaysInMonth(Date.Year, Date.Month);

		if (RemainingDays > CurrentMonthDays)
		{
			RemainingDays -= CurrentMonthDays;
			Date.Month++;

			if (Date.Month > 12)
			{
				Date.Month = 1;
				Date.Year++;
			}
		}
		else
		{
			Date.Day = RemainingDays;
			break;
		}
	}
	
	return Date;
}

int main()
{
	stDate Date = ReadFullDate();
	int DaysToAdd = ReadDaysToAdd();
	stDate DateAfterAddingDays = AddDaysToDate(DaysToAdd, Date);

	cout << "\nDate before adding is: " << Date.Day << "/" <<
		Date.Month << "/" << Date.Year << endl;

	cout << "Date after adding is: " <<
		DateAfterAddingDays.Day << "/" << DateAfterAddingDays.Month <<
		"/" << DateAfterAddingDays.Year << endl;

	return 0;
}