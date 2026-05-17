//Date Library
#pragma warning(disable : 4996)
#pragma once

#include <iostream>
#include <vector>
#include <string>


using namespace std;
class clsDate
{
private:
	short _Day = 1;
	short _Month = 1;
	short _Year = 1900;

	vector <string> SpiltString(string S1, string delim)
	{
		vector <string>vString;


		cout << "\n";
		short  pos = 0;
		string sWord;


		while ((pos = S1.find(delim)) != std::string::npos)
		{
			sWord = S1.substr(0, pos);
			if (sWord != "")
			{
				vString.push_back(sWord);
			}

			S1.erase(0, pos + delim.length());
		}

		if (S1 != "")
		{
			vString.push_back(S1);
		}
		return vString;
	}
public:



	clsDate()

	{
		time_t t = time(0);

		tm* now = localtime(&t);

		_Day = now->tm_mday;

		_Month = now->tm_mon + 1;

		_Year = now->tm_year + 1900;
	}

	clsDate(string sDate)
	{
		vector<string>vDate;
		vDate = SpiltString(sDate, "/");

		_Day = stoi(vDate[0]);
		_Month = stoi(vDate[1]);
		_Year = stoi(vDate[2]);

	}
	clsDate(short Day, short Month, short Year)
	{
		_Day = Day;
		_Month = Month;
		_Year = Year;

	}

	clsDate(short DateOrderInYear, short Year)
	{
		clsDate Date1 = GetDatFromDayOrderInYear(DateOrderInYear, Year);
		_Day = Date1._Day;
		_Month = Date1._Month;
		_Year = Date1._Year;

	}

	void SetDay(short Day)
	{
		_Day = Day;
	}

	short GetDay()
	{
		return _Day;
	}

	__declspec(property(get = GetDay, put = SetDay))short Day;


	void SetMonth(short Month)
	{
		_Month = Month;
	}

	short GetMonth()
	{
		return _Month;
	}

	__declspec(property(get = GetMonth, put = SetMonth))short Month;


	void SetYear(short Year)
	{
		_Year = Year;
	}

	short GetYear()
	{
		return _Year;
	}

	__declspec(property(get = GetYear, put = SetYear))short Year;



	void Print()
	{
		cout << DateToString();
	}


	static clsDate GetSystemDate()

	{

		//system date

		time_t t = time(0);

		tm* now = localtime(&t);

		short Day, Month, Year;

		Year = now->tm_year + 1900;

		Month = now->tm_mon + 1;

		Day = now->tm_mday;

		return clsDate(Day, Month, Year);

	}


	static string GetSystemDateTimeString()
	{
		//system datetime string
		time_t t = time(0);
		tm* now = localtime(&t);

		short Day, Month, Year, Hour, Minute, Second;

		Year = now->tm_year + 1900;
		Month = now->tm_mon + 1;
		Day = now->tm_mday;
		Hour = now->tm_hour;
		Minute = now->tm_min;
		Second = now->tm_sec;

		return (to_string(Day) + "/" + to_string(Month) + "/"
			+ to_string(Year) + " - "
			+ to_string(Hour) + ":" + to_string(Minute)
			+ ":" + to_string(Second));

	}



	static bool IsValidDate(clsDate Date)
	{
		//Method 1
	   // return ((Date.Day <= NumberOfDaysInMonth(Date.Month, Date.Year)&&Date.Day>=1)&& (Date.Month <= 12 && Date.Month >= 1));

		//Method 2
		if (Date.Day < 1 || Date.Day>31)
			return false;

		if (Date.Month > 12 || Date.Month < 1)
			return false;

		if (Date.Month == 2)
		{
			if (IsLeapYear(Date.Year))
			{
				if (Date.Day > 29)

					return false;

			}
			else
			{
				if (Date.Day > 28)
					return false;
			}
		}
		short DaysInMonth = NumberOfDaysInMonth(Date.Month, Date.Year);
		if (Date.Day > DaysInMonth)
			return false;

		return true;

	}

	bool IsValidDate()
	{
		return IsValidDate(*this);
	}




	static string DateToString(clsDate Date)

	{

		return to_string(Date.Day) + "/" + to_string(Date.Month) + "/" + to_string(Date.Year);
	}

	string DateToString()

	{

		return DateToString(*this);
	}




	static bool IsLeapYear(short Year)
	{
		return (Year % 4 == 0 && Year % 100 != 0 || Year % 400 == 0);
	}

	bool IsLeapYear()
	{
		return IsLeapYear(_Year);
	}





	static short CalucletDaysInYear(int Year)
	{
		return IsLeapYear(Year) ? 366 : 365;

	}

	short CalucletDaysInYear()
	{
		return  CalucletDaysInYear(_Year);
	}





	static short CalucletHoursInYear(int Year)
	{
		return  CalucletDaysInYear(Year) * 24;
	}

	short CalucletHoursInYear()
	{
		return CalucletHoursInYear(_Year);
	}





	static int CalucletMinutesInYear(int Year)
	{
		return  CalucletHoursInYear(Year) * 60;
	}
	int  CalucletMinutesInYear()
	{
		return CalucletMinutesInYear(_Year);
	}





	static int CalucletSecondsInYear(int Year)
	{
		return  CalucletMinutesInYear(Year) * 60;
	}

	int CalucletSecondsInYear()
	{
		return CalucletSecondsInYear(_Year);
	}






	static short NumberOfDaysInMonth(short Mounth, short Year)
	{
		short Days[12] = { 31, 28 , 31 , 30 , 31 , 30,31,31,30 ,31 ,30,31 };

		return (Mounth == 2) ? (IsLeapYear(Year)) ? 29 : 28 :
			Days[Mounth - 1];
	}

	short  NumberOfDaysInMonth()
	{
		return  NumberOfDaysInMonth(_Month, _Year);
	}




	static short NumberOfHoursInMounth(short Mounth, short Year)
	{
		return   NumberOfDaysInMonth(Mounth, Year) * 24;
	}
	short NumberOfHoursInMounth()
	{
		return NumberOfHoursInMounth(_Month, _Year);
	}



	static int NumberOfMinutesInMonth(short Mounth, short Year)
	{
		return  NumberOfHoursInMounth(Mounth, Year) * 60;
	}
	int NumberOfMinutesInMonth()
	{
		return NumberOfMinutesInMonth(_Month, _Year);
	}




	static int NumberOfSecondsInMounth(short Mounth, short Year)
	{
		return  NumberOfMinutesInMonth(Mounth, Year) * 60;
	}

	int  NumberOfSecondsInMounth()
	{
		return  NumberOfSecondsInMounth(_Month, _Year);
	}




	static short DayOfWeekOrder(short Day, short Mounth, short Year)
	{
		short a = (14 - Mounth) / 12;
		short y = Year - a;
		short m = Mounth + (12 * a) - 2;

		return (Day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12)) % 7;
	}

	short  DayOfWeekOrder()
	{
		return DayOfWeekOrder(_Day, _Month, _Year);
	}




	static string DayShortName(short DayOfWeekOrder)
	{

		string arrDayNames[] = { "Sun", "Mon", "Tue", "wed", "Thu", "Fri", "Sat" };

		return arrDayNames[DayOfWeekOrder];

	}

	string DayShortName()
	{
		string arrDayNames[] =

		{ "Sun", "Mon", "Tue", "wed", "Thu", "Fri", "Sat" };

		return arrDayNames[DayOfWeekOrder(_Day, Month, Year)];

	}




	static string MonthName(short MounthNumber)
	{
		string arrMounths[13] = { " ","Jan", "Feb" , "Mar" , "Apr","May","Jun","Jul" , "Aug" , "Sep" , "Oct" , "Nov" ,"Dec" };

		return (arrMounths[MounthNumber]);

	}

	string  MonthName()
	{
		return MonthName(_Month);
	}





	static void PrintCalenderMounth(short Mounth, short Year)
	{

		short current = clsDate::DayOfWeekOrder(1, Mounth, Year);
		short NumberOfDays = NumberOfDaysInMonth(Mounth, Year);



		printf("\n -------------------%s------------------------\n\n", MonthName(Mounth).c_str());
		printf("    Sun   Mon   Tue   Wed   Thu   Fri   Sat  \n");

		short i;
		for (i = 0;i < current;i++)
			printf("      ");

		for (short j = 1;j <= NumberOfDays;j++)
		{
			printf("%6d", j);
			if (++i == 7)
			{
				i = 0;
				printf("\n");
			}
		}
		printf("\n -------------------------------------------\n");

	}

	void PrintCalenderMounth()
	{
		PrintCalenderMounth(_Month, _Year);
	}




	static void PrintAllMounthsInYear(short Year)
	{
		printf("\n -------------------------------------------\n");
		cout << "\n                     Calender " << Year << endl;
		printf("\n -------------------------------------------\n");

		for (short i = 1; i <= 12;i++)
		{
			PrintCalenderMounth(i, Year);
			cout << endl;
		}
	}

	void PrintAllMounthsInYear()
	{
		printf("\n -------------------------------------------\n");
		cout << "\n                     Calender " << Year << endl;
		printf("\n -------------------------------------------\n");

		for (short i = 1; i <= 12;i++)
		{
			PrintCalenderMounth(i, _Year);
			cout << endl;
		}
	}





	static  short NumberOfDaysFromTheBeginingOfTheYear(short Day, short Mounth, short Year)
	{
		short TotalDays = 0;

		for (short i = 1;i <= Mounth - 1;i++)
		{
			TotalDays += NumberOfDaysInMonth(i, Year);
		}
		TotalDays += Day;

		return TotalDays;
	}

	short NumberOfDaysFromTheBeginingOfTheYear()
	{
		return NumberOfDaysFromTheBeginingOfTheYear(_Day, _Month, _Year);
	}




	static clsDate GetDatFromDayOrderInYear(short DayOrderINYear, short Year)
	{
		clsDate Date;
		short RemainingDays = DayOrderINYear;
		short MonthDays = 0;

		Date.Year = Year;
		Date.Month = 1;

		while (true)
		{
			MonthDays = NumberOfDaysInMonth(Date.Month, Year);
			if (RemainingDays > MonthDays)
			{
				RemainingDays -= MonthDays;
				Date.Month++;
			}
			else
			{
				Date.Day = RemainingDays;
				break;
			}
		}
		return Date;
	}



	void AddDays(short Days)
	{

		short RemainingDays = Days + NumberOfDaysFromTheBeginingOfTheYear(_Day, _Month, _Year);

		short MonthDays = 0;

		_Month = 1;

		while (true)

		{

			MonthDays = NumberOfDaysInMonth(_Month, _Year);

			if (RemainingDays > MonthDays)
			{
				RemainingDays -= MonthDays;

				_Month++;

				if (_Month > 12)
				{

					_Month = 1;

					Year++;
				}

			}


			else

			{

				_Day = RemainingDays;

				break;

			}

		}

	}






	static bool IsDate1LessThanDate2(clsDate Date, clsDate Date2)
	{
		return (Date.Year < Date2.Year) ? true :
			((Date.Year == Date2.Year) ? (Date.Month < Date2.Month ? true :
				(Date.Month == Date2.Month ? Date.Day < Date2.Day : false)) : false);


	}

	bool IsDate1LessThanDate2(clsDate Date2)
	{
		return IsDate1LessThanDate2(*this, Date2);
	}




	static bool IsDate1EqualDate2(clsDate Date, clsDate Date2)
	{
		return (Date.Year == Date2.Year) ?
			((Date.Month == Date2.Month) ? ((Date.Day == Date2.Day) ? true : false) : false) : false;


	}

	bool IsDate1EqualDate2(clsDate Date2)
	{
		return IsDate1EqualDate2(*this, Date2);
	}




	static bool IsLastDayInMonth(clsDate Date)
	{
		return(Date.Day == NumberOfDaysInMonth(Date.Month, Date.Year));


	}

	bool IsLastDayInMonth()
	{
		return IsLastDayInMonth(*this);
	}




	static bool IsLastMonthInYear(short Month)
	{

		return(Month == 12);

	}



	static clsDate IncreaseDateByOneDay(clsDate Date)
	{

		if (IsLastDayInMonth(Date))
		{


			if (IsLastMonthInYear(Date.Month))

			{
				Date.Year++;
				Date.Month = 1;
				Date.Day = 1;

			}

			else
			{
				Date.Month++;
				Date.Day = 1;

			}


		}

		else
		{
			Date.Day++;
		}
		return Date;
	}

	void IncreaseDateByOneDay()
	{
		*this = IncreaseDateByOneDay(*this);
	}




	static void SwapDates(clsDate& Date1, clsDate& Date2)
	{
		clsDate Temp;

		Temp.Day = Date1.Day;
		Temp.Month = Date1.Month;
		Temp.Year = Date1.Year;


		Date1.Day = Date2.Day;
		Date1.Month = Date2.Month;
		Date1.Year = Date2.Year;


		Date2.Day = Temp.Day;
		Date2.Month = Temp.Month;
		Date2.Year = Temp.Year;

	}




	static  int GetDiffrinceInDays(clsDate Date1, clsDate Date2, bool IncludeEndDay = false)
	{
		int Days = 0;
		short SwapFlagValue = 1;

		if (!IsDate1LessThanDate2(Date1, Date2))
		{
			SwapDates(Date1, Date2);
			SwapFlagValue = -1;
		}
		{

			while (IsDate1LessThanDate2(Date1, Date2))
			{
				Days++;
				Date1 = IncreaseDateByOneDay(Date1);

			}
			return IncludeEndDay ? ++Days * SwapFlagValue : Days * SwapFlagValue;

		}


	}

	int GetDiffrinceInDays(clsDate Date2, bool IncludeEndDay = false)
	{
		return GetDiffrinceInDays(*this, Date2, IncludeEndDay);
	}




	static short CalculateMyAgeInDays(clsDate DateOfBrith)
	{
		return GetDiffrinceInDays(DateOfBrith, clsDate::GetSystemDate(), true);
	}





	clsDate IncreaceDateByXDay(short Days, clsDate Date)
	{
		for (short i = 1;i <= Days;i++)
		{
			Date = IncreaseDateByOneDay(Date);
		}
		return Date;
	}

	void IncreaceDateByXDay(short Days)
	{
		IncreaceDateByXDay(Days, *this);
	}






	static clsDate IncreaceDateByOneWeek(clsDate Date)
	{
		for (short i = 1;i <= 7;i++)
		{
			Date = IncreaseDateByOneDay(Date);
		}
		return Date;
	}

	void IncreaceDateByOneWeek()
	{
		*this = IncreaceDateByOneWeek(*this);
	}








	static clsDate IncreaceDateByXWeek(short Weeks, clsDate Date)
	{
		for (short i = 1;i <= Weeks;i++)
		{
			Date = IncreaceDateByOneWeek(Date);
		}
		return Date;
	}

	void IncreaceDateByXWeek(short Weeks)
	{
		*this = IncreaceDateByXWeek(Weeks, *this);
	}



	static clsDate IncreaceDateByOneMonth(clsDate Date)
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

		short NumberOfDaysInCurrentMonth = NumberOfDaysInMonth(Date.Month, Date.Year);
		if (Date.Day > NumberOfDaysInCurrentMonth)
		{
			Date.Day = NumberOfDaysInCurrentMonth;
		}
		return Date;
	}

	void IncreaceDateByOneMonth()
	{
		*this = IncreaceDateByOneMonth(*this);

	}




	static clsDate IncreaceDateByXMonth(short Month, clsDate Date)
	{
		for (short i = 1;i <= Month;i++)
		{
			Date = IncreaceDateByOneMonth(Date);
		}
		return Date;
	}

	void  IncreaceDateByXMonth(short Month)
	{
		IncreaceDateByXMonth(Month, *this);
	}




	static clsDate IncreaceDateByOneYear(clsDate Date)
	{
		Date.Year++;
		return Date;
	}
	void IncreaceDateByOneYear()
	{
		IncreaceDateByOneYear(*this);
	}




	static clsDate IncreaceDateByXYearFaster(short Year, clsDate& Date)
	{

		Date.Year += Year;

		return Date;
	}

	void IncreaceDateByXYearFaster(short Year)
	{
		IncreaceDateByXYearFaster(Year);
	}






	static clsDate IncreaceDateByOneDecade(clsDate Date)
	{
		Date.Year += 10;
		return Date;
	}

	void IncreaceDateByOneDecade()
	{
		IncreaceDateByOneDecade(*this);
	}






	static clsDate IncreaceDateByXDecadsFaster(short Decads, clsDate& Date)
	{

		Date.Year += Decads * 10;

		return Date;
	}

	void IncreaceDateByXDecadsFaster(short Decads)
	{
		IncreaceDateByXDecadsFaster(Decads, *this);
	}


	static clsDate IncreaceDateByOneCentury(clsDate Date)
	{
		Date.Year += 100;
		return Date;
	}
	void IncreaceDateByOneCentury()
	{
		IncreaceDateByOneCentury(*this);
	}



	static clsDate IncreaceDateByXCenturyFaster(short century, clsDate Date)
	{

		Date.Year += century * 100;

		return Date;
	}
	void  IncreaceDateByXCenturyFaster(short century)
	{
		IncreaceDateByXCenturyFaster(century, *this);
	}


	clsDate IncreaceDateByOneMillnnium(clsDate Date)
	{
		Date.Year += 1000;
		return Date;
	}

	clsDate  IncreaceDateByOneMillnnium()
	{
		IncreaceDateByOneMillnnium(*this);
	}




	static clsDate DecreaseDateByOneDay(clsDate Date)
	{
		if (Date.Day == 1)
		{
			if (Date.Month == 1)
			{
				Date.Day = 31;
				Date.Month = 12;
				Date.Year--;
			}
			else
			{
				Date.Month--;
				Date.Day = NumberOfDaysInMonth(Date.Month, Date.Year);

			}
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



	static clsDate DecreaseDateByXDay(short Days, clsDate Date)
	{
		for (short i = 1;i <= Days;i++)
		{
			Date = DecreaseDateByOneDay(Date);
		}
		return Date;
	}

	void DecreaseDateByXDay(short Days)
	{
		DecreaseDateByXDay(Days, *this);
	}




	static clsDate DecreaseDateByOneWeek(clsDate Date)
	{
		for (short i = 1;i <= 7;i++)
		{
			Date = DecreaseDateByOneDay(Date);
		}
		return Date;
	}
	void DecreaseDateByOneWeek()
	{
		DecreaseDateByOneWeek(*this);
	}




	static clsDate DecreaseDateByXWeek(short Weeks, clsDate Date)
	{
		for (short i = 1;i <= Weeks;i++)
		{
			Date = DecreaseDateByOneWeek(Date);
		}
		return Date;
	}
	void DecreaseDateByXWeek(short Weeks)
	{
		DecreaseDateByXWeek(Weeks, *this);
	}



	static clsDate DecreaseDateByOneMonth(clsDate Date)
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

		short NumberOfDaysInCurrentMonth = NumberOfDaysInMonth(Date.Month, Date.Year);
		if (Date.Day > NumberOfDaysInCurrentMonth)
		{
			Date.Day = NumberOfDaysInCurrentMonth;
		}
		return Date;
	}

	void DecreaseDateByOneMonth()
	{
		DecreaseDateByOneMonth(*this);
	}





	static clsDate DecreaseDateByXMonth(short Month, clsDate Date)
	{
		for (short i = 1;i <= Month;i++)
		{
			Date = DecreaseDateByOneMonth(Date);
		}
		return Date;
	}

	void  DecreaseDateByXMonth(short Month)
	{
		DecreaseDateByXMonth(Month, *this);
	}





	static clsDate DecreaseDateByOneYear(clsDate Date)
	{
		Date.Year--;
		return Date;
	}
	void DecreaseDateByOneYear()
	{
		DecreaseDateByOneYear(*this);
	}




	static clsDate DecreaseDateByXYear(short Year, clsDate Date)
	{
		for (short i = 1;i <= Year;i++)
		{
			Date = DecreaseDateByOneYear(Date);
		}
		return Date;
	}

	void DecreaseDateByXYear(short Year)
	{
		DecreaseDateByXYear(Year, *this);
	}






	static clsDate DecreaseDateByOneDecade(clsDate Date)
	{
		Date.Year -= 10;
		return Date;
	}

	void DecreaseDateByOneDecade()
	{
		DecreaseDateByOneDecade(*this);
	}




	static clsDate DecreaseDateByXDecadsFaster(short Decads, clsDate Date)
	{

		Date.Year -= Decads * 10;

		return Date;
	}
	void DecreaseDateByXDecadsFaster(short Decads)
	{
		DecreaseDateByXDecadsFaster(Decads, *this);
	}




	static clsDate DecreaseDateByOneCentury(clsDate Date)
	{
		Date.Year -= 100;
		return Date;
	}

	void DecreaseDateByOneCentury()
	{
		DecreaseDateByOneCentury(*this);
	}


	static clsDate DecreaseDateByXCentury(short century, clsDate Date)
	{
		for (short i = 1;i <= century;i++)
		{
			Date = DecreaseDateByOneCentury(Date);
		}
		return Date;
	}
	void DecreaseDateByXCentury(short century)
	{
		DecreaseDateByXCentury(century, *this);
	}



	static clsDate DecreaseDateByXCenturyFaster(short century, clsDate Date)
	{

		Date.Year -= century * 100;

		return Date;
	}
	void DecreaseDateByXCenturyFaster(short century)
	{
		DecreaseDateByXCenturyFaster(century, *this);
	}




	static clsDate DecreaseDateByOneMillnnium(clsDate Date)
	{
		Date.Year -= 1000;
		return Date;
	}

	void DecreaseDateByOneMillnnium()
	{
		DecreaseDateByOneMillnnium(*this);
	}






	static bool IsEndOfWeek(clsDate Date)
	{
		return DayOfWeekOrder(Date.Day, Date.Month, Date.Year) == 6;
	}

	void IsEndOfWeek()
	{
		IsEndOfWeek(*this);

	}








	static bool IsWeekEnd(clsDate Date)
	{
		return DayOfWeekOrder(Date.Day, Date.Month, Date.Year) == 6 || DayOfWeekOrder(Date.Day, Date.Month, Date.Year) == 5;
	}

	void IsWeekEnd()
	{
		IsWeekEnd(*this);
	}

	static bool IsBusinessDay(clsDate Date)
	{
		// return DayOfWeekOrder(Date) != 6 && DayOfWeekOrder(Date) != 5;

		return(!IsWeekEnd(Date));
	}

	void IsBusinessDay()
	{
		IsBusinessDay(*this);
	}








	static short DaysUntilTheEndOfWeek(clsDate Date)
	{
		// short Day = 0;
		// while (DayOfWeekOrder(Date) != 6)
		// {
		//     Day++;
		//     Date= IncreaceDateByOneDay(Date);
		// }
		// return Day;


		 //Method 2
		return 6 - DayOfWeekOrder(Date.Day, Date.Month, Date.Year);
	}

	short DaysUntilTheEndOfWeek()
	{
		return DaysUntilTheEndOfWeek(*this);
	}







	static short DaysUntilTheEndOfMonth(clsDate Date)
	{
		// short Day = 0;
		// while ( Date.Day!= NumberOfDaysInMonth(Date.Month, Date.Year))
		// {
		//     Day++;
		//     Date = IncreaceDateByOneDay(Date);
		// }
		// return Day;


		//Method 2
		clsDate EndOfMonthDate;

		EndOfMonthDate.Day = NumberOfDaysInMonth(Date.Month, Date.Year);
		EndOfMonthDate.Month = Date.Month;
		EndOfMonthDate.Year = Date.Year;

		return GetDiffrinceInDays(Date, EndOfMonthDate, true);

	}

	short DaysUntilTheEndOfMonth()
	{
		return DaysUntilTheEndOfMonth(*this);
	}





	static short DaysUntilTheEndOfYear(clsDate Date)
	{

		//return NumberOfDaysInYear(Date.Year)-  NumberOfDaysFromBegningTheYear(Date.Day,Date.Month,Date.Year);


		//Method 2

		clsDate EndOfYearDate;

		EndOfYearDate.Day = 31;
		EndOfYearDate.Month = 12;
		EndOfYearDate.Year = Date.Year;

		return GetDiffrinceInDays(Date, EndOfYearDate, true);
	}


	short DaysUntilTheEndOfYear()
	{
		return DaysUntilTheEndOfYear(*this);
	}






	static short CalculateBusinessDays(clsDate DateFrom, clsDate DateTo)
	{

		short Days = 0;

		while (IsDate1LessThanDate2(DateFrom, DateTo))

			if (IsBusinessDay(DateFrom)) Days++;
		{

			DateFrom = IncreaseDateByOneDay(DateFrom);

		}

		return Days;

	}








	static short CalculateVactionDays(clsDate DateFrom, clsDate DateTo)
	{
		int Days = 0;
		while (IsDate1LessThanDate2(DateFrom, DateTo))
		{
			if (!IsWeekEnd(DateFrom))

				Days++;
			DateFrom = IncreaseDateByOneDay(DateFrom);


		}
		return Days;
	}














	clsDate CalculateVactionReturnDate(clsDate DateFrom, short VactionDays)
	{
		short WeekEndCount = 0;


		while (IsWeekEnd(DateFrom))
		{
			DateFrom = IncreaseDateByOneDay(DateFrom);
		}

		for (short i = 1;i <= VactionDays + WeekEndCount;i++)
		{

			if (IsWeekEnd(DateFrom))
			{
				WeekEndCount++;

			}
			DateFrom = IncreaseDateByOneDay(DateFrom);

		}

		while (IsWeekEnd(DateFrom))
		{
			DateFrom = IncreaseDateByOneDay(DateFrom);
		}

		return DateFrom;
	}





	static bool IsDate1AfterDate2(clsDate Date1, clsDate Date2)
	{
		return (!IsDate1LessThanDate2(Date1, Date2) && !IsDate1EqualDate2(Date1, Date2));
	}

	bool IsDate1AfterDate2(clsDate Date2)
	{
		return IsDate1AfterDate2(*this, Date2);
	}






	enum enDateCompare { Befor = -1, Equal = 0, After = 1 };
	static enDateCompare CompareDates(clsDate Date1, clsDate Date2)
	{
		if (IsDate1LessThanDate2(Date1, Date2)) return enDateCompare::Befor;
		if (IsDate1AfterDate2(Date1, Date2)) return enDateCompare::After;

		// if (IsDate1EqualDate2(Date1, Date2)) return enDateCompare::Equal;

		 //faster
		return enDateCompare::Equal;
	}

	enDateCompare CompareDates(clsDate Date2)
	{
		return   CompareDates(*this, Date2);
	}










};

