// انا قعدت ساعتين اكتب في الكود ده بس طلع منطقه غلط في الاخر
// انا ممسحتوش عشان صعب عليا تعبي
//عموما الكود ده الدوال اللي متضافه جديد فيه يعني مش موجوده في كود تاني قبله
// غلط متاخدهاش
// اللي هما الدوالي اللي في السطور 77 و 100 و 125 و 141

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

int CountDaysBetweenToYears(short Year1, short Year2)
{
	int DaysCounterInYears = 0;

	if (Year1 > Year2 || Year1 == Year2)
	{
		cout << "Sorry, you have to make Year2 Greater than Year1." << endl;
		return 0;
	}
	else
	{
		for (int i = Year1; i <= Year2; i++)
		{
			if (isLeapYear(i))
				DaysCounterInYears += 366;
			else
				DaysCounterInYears += 365;
		}
	}

	return DaysCounterInYears;
}

short CountDaysBetweenToMonths(stDate Date1, stDate Date2)
{
	short DaysCounterInMonths = 0;

	if (Date1.Month < 1 || Date1.Month > 12 || Date2.Month < 1 || Date2.Month > 12)
	{
		cout << "Invaild Month." << endl;
		return 0;
	}
	else
	{
		for (int i = 1; i <= Date1.Month; i++)
		{
			DaysCounterInMonths += NumberOfDaysInMonth(Date1.Year, i);
		}
		
		for (int i = 1; i <= Date2.Month; i++)
		{
			DaysCounterInMonths += NumberOfDaysInMonth(Date2.Year, i);
		}
	}

	return DaysCounterInMonths;
}

short CountDays(stDate Date1, stDate Date2)
{
	short DaysCounter = 0;

	if (Date1.Day > NumberOfDaysInMonth(Date1.Year, Date1.Month) ||
		 Date2.Day > NumberOfDaysInMonth(Date2.Year, Date2.Month))
	{
		cout << "Invaild day number." << endl;
			return 0;
	}
	else
	{
		return Date1.Day + Date2.Day;
	} 
}

int GetDiffrenceInDays(stDate Date1, stDate Date2, bool InculdeLastDay = false)
{
	// Check Date1 is before Date 2
	while (!IsDate1BeforeDate2(Date1, Date2) || IsDate1EqualsDate2(Date1, Date2))
	{
		cout << "\nSorry, but [" << Date1.Day << "/" << Date1.Month << "/" << Date1.Year
			<< "] is Not before [" << Date2.Day << "/" << Date2.Month << "/"
			<< Date2.Year << "] Please make Date 1 before Date 2:\n" << endl;
		
		cout << "Date 1:" << endl;
		Date1 = ReadFullDate();

		cout << "\nDate 2: " << endl;
		Date2 = ReadFullDate();
	}

	int Diff = CountDaysBetweenToYears(Date1.Year, Date2.Year) +
		CountDaysBetweenToMonths(Date1, Date2) + CountDays(Date1, Date2);

	if (InculdeLastDay)
		return Diff;
	else
		return Diff - 1;
}

int main()
{
	cout << "Date 1:" << endl;
	stDate Date1 = ReadFullDate();

	cout << "\nDate 2:" << endl;
	stDate Date2 = ReadFullDate();

	cout << "\nDiffrance = " << GetDiffrenceInDays(Date1, Date2) << endl;
	cout << "Diffrance (Including last day) = " <<
		GetDiffrenceInDays(Date1, Date2, true) << endl;

    return 0;
}