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

bool IsDate1BeforeDate2(stDate Date1, stDate Date2)
{
	return (Date1.Year < Date2.Year) ? true : ((Date1.Year == Date2.Year) ? (Date1.Month < Date2.Month ? true : (Date1.Month == Date2.Month ? Date1.Day < Date2.Day : false)) : false);
}

bool IsDate1EqualsDate2(stDate Date1, stDate Date2)
{
	return (Date1.Year == Date2.Year) && (Date1.Month == Date2.Month) && (Date1.Day == Date2.Day);
}

bool IsDate1AfterDate2(stDate Date1, stDate Date2)
{
	return (!IsDate1BeforeDate2(Date1, Date2)) && (!IsDate1EqualsDate2(Date1, Date2));
}

int main()
{
	cout << "Date 1: " << endl;
	stDate Date1 = ReadFullDate();

	cout << "\nDate 2: " << endl;
	stDate Date2 = ReadFullDate();

	if (IsDate1AfterDate2(Date1, Date2))
	{
		cout << "\nYes, Date1: [" << Date1.Day << "/" << Date1.Month << "/"
			<< Date1.Year << "] is after Date2: [" << Date2.Day << "/"
			<< Date2.Month << "/" << Date2.Year << "]." << endl;
	}
	else
	{
		cout << "\nNo, Date1: [" << Date1.Day << "/" << Date1.Month << "/"
			<< Date1.Year << "] is NOT after Date2: [" << Date2.Day << "/"
			<< Date2.Month << "/" << Date2.Year << "]." << endl;
	}

	system("pause > 0");

	return 0;
}