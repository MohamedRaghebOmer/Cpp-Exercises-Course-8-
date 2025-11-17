#include <iostream>
using namespace std;

struct stDate
{
	short Year;
	short Month;
	short Day;
};

struct stPeriod
{
	stDate StartDate;
	stDate EndDate;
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

enum enCompare { Before = -1, Equal = 0, After = 1 };

enCompare CompareDates(stDate Date1, stDate Date2)
{
	return (IsDate1BeforeDate2(Date1, Date2)) ? Before : (IsDate1EqualsDate2(Date1, Date2)) ? Equal : After;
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

bool IsDateInPeriod(stPeriod Period, stDate Date)
{
	return !(CompareDates(Date, Period.StartDate) == enCompare::Before ||
		CompareDates(Date, Period.EndDate) == enCompare::After);
}

void SwapDates(stDate& Date1, stDate& Date2)
{
	stDate Temp;

	Temp = Date1;
	Date1 = Date2;
	Date2 = Temp;
}

int GetDifferenceInDays(stDate Date1, stDate Date2, bool IncludeEndDay = false)
{
	int Days = 0;
	short SwapFlagvalue = 1;

	if (!IsDate1BeforeDate2(Date1, Date2))
	{
		SwapDates(Date1, Date2);
		SwapFlagvalue = -1;
	}

	while (!IsDate1EqualsDate2(Date1, Date2))
	{
		Date1 = IncreaseDateByOneDay(Date1);
		Days++;
	}

	int Result = IncludeEndDay ? ++Days : Days;

	return Result * SwapFlagvalue;
}

int PeriodLengthInDays(stPeriod Period, bool IncludeEndDay = false)
{
	return GetDifferenceInDays(Period.StartDate, Period.EndDate, IncludeEndDay);
}

bool IsOverLapPeriods(stPeriod Period1, stPeriod Period2)
{
	if (
		CompareDates(Period1.EndDate, Period2.StartDate) == enCompare::Before
		||
		CompareDates(Period2.StartDate, Period1.EndDate) == enCompare::After
		)
		return false;
	else
		return true;
}

int CountOverlapedDays(stPeriod Period1, stPeriod Period2)
{
	if (!IsOverLapPeriods(Period1, Period2))
		return 0;

	int Period1Length = PeriodLengthInDays(Period1, true);
	int Period2Length = PeriodLengthInDays(Period2, true);
	int OverlapedDaysCounter = 0;


	if (Period1Length < Period2Length)
	{
		while (IsDate1BeforeDate2(Period1.StartDate, Period1.EndDate))
		{
			if (IsDateInPeriod(Period2, Period1.StartDate))
				OverlapedDaysCounter++;

			Period1.StartDate = IncreaseDateByOneDay(Period1.StartDate);
		}
	}
	else
	{
		while (IsDate1BeforeDate2(Period2.StartDate, Period2.EndDate))
		{
			if (IsDateInPeriod(Period1, Period2.StartDate))
				OverlapedDaysCounter++;

			Period2.StartDate = IncreaseDateByOneDay(Period2.StartDate);
		}
	}

	return OverlapedDaysCounter;
}

stPeriod ReadPeriod()
{
	stPeriod Period;

	cout << "Start date:" << endl;
	Period.StartDate = ReadFullDate(); // Read Period1 start date

	cout << "\nEnd date:" << endl;
	Period.EndDate = ReadFullDate(); //  Read Period1 end date

	// Check if Period begining before it's ending.
	while (IsDate1AfterDate2(Period.StartDate, Period.EndDate))
	{
		cout << "\nInvaild Period, You have to make begining before ending." << endl;
		cout << "Please try again:" << endl;

		cout << "\nStart date:" << endl;
		Period.StartDate = ReadFullDate();

		cout << "\nEnd date:" << endl;
		Period.EndDate = ReadFullDate();
	}

	return Period;
}

int main()
{
	cout << "====================[Peroid 1]====================" << endl;
	stPeriod Period1 = ReadPeriod();

	cout << "\n\n====================[Peroid 2]====================" << endl;
	stPeriod Period2 = ReadPeriod();

	cout << "\nOverlaped days count is: [" << CountOverlapedDays(Period1, Period2)
		<< "] Days(s)." << endl;

	return 0;
}