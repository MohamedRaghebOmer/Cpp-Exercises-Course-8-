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

stDate IncreaseDateByOneDay(stDate& Date)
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

stDate IncreaseDateByXDays(stDate& Date, short X)
{
	for (int i = 0; i < X; i++)
	{
		Date = IncreaseDateByOneDay(Date);
	}

	return Date;
}

stDate IncreaseDateByOneWeek(stDate& Date)
{
	return Date = IncreaseDateByXDays(Date, 7);
}

stDate IncreaseDateByXWeeks(stDate& Date, short X)
{
	for (int i = 0; i < X; i++)
	{
		Date = IncreaseDateByOneWeek(Date);
	}

	return Date;
}

stDate IncreaseDateByOneMonth(stDate& Date)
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
	
	short DaysInNewMonth = NumberOfDaysInMonth(Date.Year, Date.Month);

	if (Date.Day > DaysInNewMonth)
		Date.Day = DaysInNewMonth;

	return Date;
}

stDate IncreaseDateByXMonths(stDate& Date, short X)
{
	for (int i = 0; i < X; i++)
	{
		Date = IncreaseDateByOneMonth(Date);
	}

	return Date;
}

stDate IncreaseDateByOneYear(stDate& Date)
{
	Date.Year++;

	short DaysInNewMonth = NumberOfDaysInMonth(Date.Year, Date.Month);

	if (Date.Day > DaysInNewMonth)
		Date.Day = DaysInNewMonth;

	return Date;
}

stDate IncreaseDateByXYears(stDate& Date, short X)
{
	for (int i = 0; i < X; i++)
	{
		Date = IncreaseDateByOneYear(Date);
	}

	return Date;
}

stDate IncreaseDateByXYearsFaster(stDate& Date, short X)
{
	Date.Year += X;

	short DaysInNewMonth = NumberOfDaysInMonth(Date.Year, Date.Month);

	if (Date.Day > DaysInNewMonth)
		Date.Day = DaysInNewMonth;

	return Date;
}

stDate IncreaseDateByOneDecade(stDate& Date)
{
	return Date = IncreaseDateByXYears(Date, 10);
}

stDate IncreaseDateByXDecades(stDate& Date, short X)
{

	for (int i = 0; i < X; i++)
	{
		short DaysInNewMonth = NumberOfDaysInMonth(Date.Year, Date.Month);
		
		Date = IncreaseDateByOneDecade(Date);
		
		if (Date.Day > DaysInNewMonth)
			Date.Day = DaysInNewMonth;
	}

	return Date;
}

stDate IncreaseDateByXDecadesFaster(stDate& Date, short X)
{
	Date.Year += X * 10;

	short DaysInNewMonth = NumberOfDaysInMonth(Date.Year, Date.Month);

	if (Date.Day > DaysInNewMonth)
		Date.Day = DaysInNewMonth;

	return Date;
}

stDate IncreaseDateByOneCentury(stDate& Date)
{
	Date.Year += 100;

	short DaysInNewMonth = NumberOfDaysInMonth(Date.Year, Date.Month);

	if (Date.Day > DaysInNewMonth)
		Date.Day = DaysInNewMonth;

	return Date;
}

stDate IncreaseDateByOneMillennium(stDate& Date)
{
	Date.Year += 1000;

	short DaysInNewMonth = NumberOfDaysInMonth(Date.Year, Date.Month);

	if (Date.Day > DaysInNewMonth)
		Date.Day = DaysInNewMonth;

	return Date;
}

void PrintResult(stDate Date)
{
	cout << "\n\nDate after adding:" << endl;

	Date = IncreaseDateByOneDay(Date);
	cout << "\n01-Adding one day is: " <<
		Date.Day << "/" << Date.Month << "/" << Date.Year << endl;

	Date = IncreaseDateByXDays(Date, 10);
	cout << "02-Adding 10 days is: " <<
		Date.Day << "/" << Date.Month << "/" << Date.Year << endl;

	Date = IncreaseDateByOneWeek(Date);
	cout << "03-Adding one week is: " <<
		Date.Day << "/" << Date.Month << "/" << Date.Year << endl;


	Date = IncreaseDateByXWeeks(Date, 10);
	cout << "04-Adding 10 weeks is: " <<
		Date.Day << "/" << Date.Month << "/" << Date.Year << endl;

	Date = IncreaseDateByOneMonth(Date);
	cout << "05-Adding one month is: " <<
		Date.Day << "/" << Date.Month << "/" << Date.Year << endl;

	Date = IncreaseDateByXMonths(Date, 5);
	cout << "06-Adding 5 months is: " <<
		Date.Day << "/" << Date.Month << "/" << Date.Year << endl;


	Date = IncreaseDateByOneYear(Date);
	cout << "07-Adding One year is: " <<
		Date.Day << "/" << Date.Month << "/" << Date.Year << endl;


	Date = IncreaseDateByXYears(Date, 10);
	cout << "08-Adding 10 years is: " <<
		Date.Day << "/" << Date.Month << "/" << Date.Year << endl;


	Date = IncreaseDateByXYearsFaster(Date, 10);
	cout << "09-Adding 10 years faster is: " <<
		Date.Day << "/" << Date.Month << "/" << Date.Year << endl;


	Date = IncreaseDateByOneDecade(Date);
	cout << "10-Adding one decade is: " <<
		Date.Day << "/" << Date.Month << "/" << Date.Year << endl;


	Date = IncreaseDateByXDecades(Date, 10);
	cout << "11-Adding 10 decades is: " <<
		Date.Day << "/" << Date.Month << "/" << Date.Year << endl;


	Date = IncreaseDateByXDecadesFaster(Date, 10);
	cout << "12-Adding 10 decades faster is: " <<
		Date.Day << "/" << Date.Month << "/" << Date.Year << endl;


	Date = IncreaseDateByOneCentury(Date);
	cout << "13-Adding one century is: " <<
		Date.Day << "/" << Date.Month << "/" << Date.Year << endl;


	Date = IncreaseDateByOneMillennium(Date);
	cout << "14-Adding one millennium is: " <<
		Date.Day << "/" << Date.Month << "/" << Date.Year << endl;

}

int main()
{
	stDate Date = ReadFullDate();
	PrintResult(Date);

	return 0;
}