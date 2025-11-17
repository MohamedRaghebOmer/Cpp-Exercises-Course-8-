#pragma warning(disable : 4996)
#include <iostream>
using namespace std;

struct stDate
{
	short Year;
	short Month;
	short Day;
};

short NumberOfDaysInMonth(short Year, short Month);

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

stDate GetSystemDate()
{
	stDate Date;

	time_t t = time(0);
	tm* now = localtime(&t);

	Date.Year = now->tm_year + 1900;
	Date.Month = now->tm_mon + 1;
	Date.Day = now->tm_mday;

	return Date;
}

short DayOfWeekOrder(stDate Date)
{
	short a = (14 - Date.Month) / 12;
	short y = Date.Year - a;
	short m = Date.Month + 12 * a - 2;

	// Sunday = 0, Monday = 1, Tuesday = 2, etc.....
	return (Date.Day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12)) % 7;
}

string DayName(short DayOrder)
{
	string Name[7] = { "Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat" };
	return Name[DayOrder];
}

bool IsEndOfWeek(short DayOrder)
{
	return DayOrder == 6;
}

bool IsWeekend(short DayOrder)
{
	return DayOrder == 5 || DayOrder == 6;
}

bool IsBusinessDay(short DayOrder)
{
	return !IsWeekend(DayOrder);
}

short DaysUntilTheEndOfWeek(short DayOrder)
{
	return 6 - DayOrder;
}

short DaysUntilEndOfMonth(stDate Date)
{
	short EndOfMonth = NumberOfDaysInMonth(Date.Year, Date.Month);
	return EndOfMonth - Date.Day;
}

short CountDaysFromStartOfYear(stDate Date)
{
	short TotalDays = 0;

	for (int i = 1; i < Date.Month; i++)
	{
		TotalDays += NumberOfDaysInMonth(Date.Year, i);
	}

	return TotalDays + Date.Day;
}

short DaysUntilTheEndOfYear(stDate Date)
{
	short CurrentDayOrderInTheYear = CountDaysFromStartOfYear(Date);

	if (isLeapYear(Date.Year))
	{
		return 366 - CurrentDayOrderInTheYear;
	}
	else
	{
		return 365 - CurrentDayOrderInTheYear;
	}
}

int main()
{
	stDate Date = GetSystemDate();
	short DayOrder = DayOfWeekOrder(Date);

	cout << "Today is " << DayName(DayOrder) << "day, " << Date.Day << "/" << Date.Month << "/"
		<< Date.Year << "." << endl;

	if (IsEndOfWeek(DayOrder))
	{
		cout << "\nToday is Saturday, the end of week! :-)" << endl;
	}
	else
	{
		cout << "\nToday is NOT the end of week :-(" << endl;
	}


	if (IsWeekend(DayOrder))
	{
		cout << "\nToday is the Weekend! :-)" << endl;
	}
	else
	{
		cout << "\nToday is NOT the Weekend :-(" << endl;
	}


	if (IsBusinessDay(DayOrder))
	{
		cout << "\nToday is Business day! :-)" << endl;
	}
	else
	{
		cout << "\nToday is NOT Business day :-(" << endl;
	}


	cout << "\nDays until end of Week = " << DaysUntilTheEndOfWeek(DayOrder)
		<< " Day(s)." << endl;

	cout << "Days until end of Month = " << DaysUntilEndOfMonth(Date)
		<< " Day(s)." << endl;

	cout << "Days until end of Year = " << DaysUntilTheEndOfYear(Date)
		<< " Day(s)." << endl;

    return 0;
}