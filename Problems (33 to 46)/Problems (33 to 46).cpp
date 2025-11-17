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

stDate DecreaseDateByOneDay(stDate& Date)
{
	if (Date.Day == 1 && Date.Month == 1) // First day in month & year
	{
		Date.Day = 31;
		Date.Month = 12;
		Date.Year--;
	}
	else if (Date.Day == 1) // First day in month
	{
		Date.Day = NumberOfDaysInMonth(Date.Year, Date.Month -1);
		Date.Month--;
	}
	else // Normal day. not first day in month
	{
		Date.Day--;
	}

	return Date;
}

stDate DecreaseDateByXDays(stDate& Date, short X)
{
	for (int i = 0; i < X; i++)
	{
		Date = DecreaseDateByOneDay(Date);
	}

	return Date;
}

stDate DecreaseDateByOneWeek(stDate& Date)
{
	return Date = DecreaseDateByXDays(Date, 7);
}

stDate DecreaseDateByXWeeks(stDate& Date, short X)
{
	for (int i = 0; i < X; i++)
	{
		Date = DecreaseDateByOneWeek(Date);
	}

	return Date;
}

stDate DecreaseDateByOneMonth(stDate& Date)
{
	if (Date.Month == 1)
	{
		Date.Month = 12;
		Date.Year--;
	}
	else
	{
		Date.Month--;
	}

	short DaysInCurrentMonth = NumberOfDaysInMonth(Date.Year, Date.Month);

	if (Date.Day > DaysInCurrentMonth)
		Date.Day = DaysInCurrentMonth;

	return Date;
}

stDate DecreaseDateByXMonths(stDate& Date, short X)
{
	for (int i = 0; i < X; i++)
	{
		Date = DecreaseDateByOneMonth(Date);
	}

	return Date;
}

stDate DecreaseDateByOneYear(stDate& Date)
{
	Date.Year--;

	short DaysInNewMonth = NumberOfDaysInMonth(Date.Year, Date.Month);

	if (Date.Day > DaysInNewMonth)
		Date.Day = DaysInNewMonth;

	return Date;
}

stDate DecreaseDateByXYears(stDate& Date, short X)
{
	for (int i = 0; i < X; i++)
	{
		Date = DecreaseDateByOneYear(Date);
	}

	return Date;
}

stDate DecreaseDateByXYearsFaster(stDate& Date, short X)
{
	Date.Year -= X;

	short DaysInNewMonth = NumberOfDaysInMonth(Date.Year, Date.Month);

	if (Date.Day > DaysInNewMonth)
		Date.Day = DaysInNewMonth;

	return Date;
}

stDate DecreaseDateByOneDecade(stDate& Date)
{
	return Date = DecreaseDateByXYears(Date, 10);
}

stDate DecreaseDateByXDecades(stDate& Date, short X)
{
	for (int i = 0; i < X; i++)
	{
		Date = DecreaseDateByOneDecade(Date);
	}

	return Date;
}

stDate DecreaseDateByXDecadesFaster(stDate& Date, short X)
{
	Date.Year -= X * 10;

	short DaysInNewMonth = NumberOfDaysInMonth(Date.Year, Date.Month);

	if (Date.Day > DaysInNewMonth)
		Date.Day = DaysInNewMonth;

	return Date;
}

stDate DecreaseDateByOneCentury(stDate& Date)
{
	Date.Year -= 100;

	short DaysInNewMonth = NumberOfDaysInMonth(Date.Year, Date.Month);

	if (Date.Day > DaysInNewMonth)
		Date.Day = DaysInNewMonth;

	return Date;
}

stDate DecreaseDateByOneMillennium(stDate& Date)
{
	Date.Year -= 1000;

	short DaysInNewMonth = NumberOfDaysInMonth(Date.Year, Date.Month);

	if (Date.Day > DaysInNewMonth)
		Date.Day = DaysInNewMonth;

	return Date;
}

void PrintResult(stDate Date)
{
	cout << "\n\nDate after Subtracting:" << endl;

	Date = DecreaseDateByOneDay(Date);
	cout << "\n01-Subtracting one day is: " <<
		Date.Day << "/" << Date.Month << "/" << Date.Year << endl;

	Date = DecreaseDateByXDays(Date, 10);
	cout << "02-Subtracting 10 days is: " <<
		Date.Day << "/" << Date.Month << "/" << Date.Year << endl;

	Date = DecreaseDateByOneWeek(Date);
	cout << "03-Subtracting one week is: " <<
		Date.Day << "/" << Date.Month << "/" << Date.Year << endl;


	Date = DecreaseDateByXWeeks(Date, 10);
	cout << "04-Subtracting 10 weeks is: " <<
		Date.Day << "/" << Date.Month << "/" << Date.Year << endl;

	Date = DecreaseDateByOneMonth(Date);
	cout << "05-Subtracting one month is: " <<
		Date.Day << "/" << Date.Month << "/" << Date.Year << endl;

	Date = DecreaseDateByXMonths(Date, 5);
	cout << "06-Subtracting 5 months is: " <<
		Date.Day << "/" << Date.Month << "/" << Date.Year << endl;


	Date = DecreaseDateByOneYear(Date);
	cout << "07-Subtracting One year is: " <<
		Date.Day << "/" << Date.Month << "/" << Date.Year << endl;


	Date = DecreaseDateByXYears(Date, 10);
	cout << "08-Subtracting 10 years is: " <<
		Date.Day << "/" << Date.Month << "/" << Date.Year << endl;


	Date = DecreaseDateByXYearsFaster(Date, 10);
	cout << "09-Subtracting 10 years faster is: " <<
		Date.Day << "/" << Date.Month << "/" << Date.Year << endl;


	Date = DecreaseDateByOneDecade(Date);
	cout << "10-Subtracting one decade is: " <<
		Date.Day << "/" << Date.Month << "/" << Date.Year << endl;


	Date = DecreaseDateByXDecades(Date, 10);
	cout << "11-Subtracting 10 decades is: " <<
		Date.Day << "/" << Date.Month << "/" << Date.Year << endl;


	Date = DecreaseDateByXDecadesFaster(Date, 10);
	cout << "12-Subtracting 10 decades faster is: " <<
		Date.Day << "/" << Date.Month << "/" << Date.Year << endl;


	Date = DecreaseDateByOneCentury(Date);
	cout << "13-Subtracting one century is: " <<
		Date.Day << "/" << Date.Month << "/" << Date.Year << endl;


	Date = DecreaseDateByOneMillennium(Date);
	cout << "14-Subtracting one millennium is: " <<
		Date.Day << "/" << Date.Month << "/" << Date.Year << endl;
}

int main()
{
	stDate Date = ReadFullDate();
	PrintResult(Date);

	return 0;
}