#pragma once
#include <iostream>
#include<stack>
#include<queue>
#include "clsDate.h"
using namespace std;	
class clsQueueLine
{
private :
	short _TotalTickets=0;
	short _AverageServeTime = 0;
	string _Prefix = "";

	class clsTicket
	{
	private :
		short _Number = 0;
		string _Prefix ;
		string _TicketTime;
		short _WaitingClients = 0;
		short _AverageServeTime = 0;
		short _ExpectedServeTime = 0;
		
	public:
		clsTicket(string Prefix, short Number, short WaitingClients, short AverageServeTime)
		{
			_Number = Number;
			_TicketTime = clsDate::GetSystemDateTimeString();
			_Prefix = Prefix;
			_WaitingClients = WaitingClients;
			_AverageServeTime = AverageServeTime;
		}
		string Prefix()
		{
			return _Prefix;
		}
		short Number()
		{
			return _Number;
		}
		string FullNumber()
		{
			return _Prefix + to_string(_Number);
		}				
		string TicketTime()
		{
			return _TicketTime;
		}
		short WaitingClients()
		{
			return _WaitingClients;
		}
		short ExpectedServeTime()
		{
			return _WaitingClients * _AverageServeTime;
		}
		void Print()
		{
			cout << "Ticket Number : " << FullNumber() << "\n";
			cout << "Ticket Time : " <<_TicketTime << "\n";
			cout << "Waiting Clients : " << _WaitingClients << "\n";
			cout << "Expected Serve Time : " << ExpectedServeTime() << " Mintus\n";

		}


	};

public:
	queue<clsTicket>QueueLine;

	clsQueueLine(string Prefix, short AverageServeTime)
	{
		_Prefix = Prefix;
		_AverageServeTime = AverageServeTime;
		_TotalTickets = 0;
	}

	void IssueTicket()
	{
		_TotalTickets++;
		clsTicket Ticket(_Prefix, _TotalTickets, WaitingClients(), _AverageServeTime);
		QueueLine.push(Ticket);
		
	}

	int WaitingClients()
	{
		return QueueLine.size();
	}
	string WhoIsNext()
	{
		if (QueueLine.empty())
		{
			cout << "No Clients in the Queue\n";
		}
		else
		{
			return QueueLine.front().FullNumber();
		}

	}
	bool ServeNextClient()
	{
		if (QueueLine.empty())
		{
			return false;
		}

		QueueLine.pop();
		return true;
	}
	short ServedClients()
	{
		return _TotalTickets - WaitingClients();
	}

	void PrintInfo()
	{
		cout << "\n\t\t\t------------------------------------------\n";
		cout << "\t\t\t|         Queue Line Information          |\n";
		cout << "\nPrefix : " << _Prefix << "\n";
		cout << "\nTotal Tickets : " << _TotalTickets << "\n";
		cout << "Served Clients : " << ServedClients() << "\n";
		cout << "Waiting Clients : " << WaitingClients() << "\n";
		cout << "\n\t\t\t------------------------------------------\n";

	}


	void PrintTicketsLineRTL()
	{
		if (QueueLine.empty())
		{
			cout << "No Clients in the Queue\n";
		}
		else
		{
			cout << "\n\t\tTickets Line : \n";	
			queue<clsTicket>TempQueue=QueueLine;
			while (!TempQueue.empty())
			{
				clsTicket Ticket = TempQueue.front();
				cout << Ticket.FullNumber() << "\t";
				TempQueue.pop();
			}
			cout << "\n";
		}
	}

	void PrintTicketLineLTR()
	{
		if (QueueLine.empty())
		{
			cout << "No Clients in the Queue\n";
		}
		else
		{
			cout << "\n\t\tTickets Line : \n";
			queue<clsTicket>TempQueueLine = QueueLine;
			stack<clsTicket>TempStackLine;
			while (!TempQueueLine.empty())
			{
				TempStackLine.push(TempQueueLine.front());
				TempQueueLine.pop();
			}

			while (!TempStackLine.empty())
			{
				clsTicket Ticket = TempStackLine.top();
				cout << Ticket.FullNumber() << "\t";
				TempStackLine.pop();
			}
			cout << "\n";
		}
	}

	void PrintAllTickets()
	{
		cout << "\n\t\t\t--------------Tickets----------------------------\n";

		if (QueueLine.empty())
		{
			cout << "No Clients in the Queue\n";
		}
		else
		{
			queue<clsTicket>TempQueueLine=QueueLine;
			while (!TempQueueLine.empty())
			{
				TempQueueLine.front().Print();
				cout << "\n\t\t\t------------------------------------------\n";
				TempQueueLine.pop();
			}

		}
	}
};

