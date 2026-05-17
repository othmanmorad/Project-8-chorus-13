#include <iostream>
#include "clsQueueLine.h"
using namespace std;    

int main()
{
    
    clsQueueLine PayBillsQueue("A0", 10);
	clsQueueLine SubscriptionsQueue("B0", 5);

	PayBillsQueue.IssueTicket();
	PayBillsQueue.IssueTicket();
	PayBillsQueue.IssueTicket();
	PayBillsQueue.IssueTicket();
	PayBillsQueue.IssueTicket();
	cout << "Pay Bills Queue Info : \n";
	PayBillsQueue.PrintInfo();	
	PayBillsQueue.PrintTicketsLineRTL();
	PayBillsQueue.PrintTicketLineLTR();
	PayBillsQueue.PrintAllTickets();

	PayBillsQueue.ServeNextClient();
	cout << "\nPay Bills Queue Info After Serving One Client : \n";
	PayBillsQueue.PrintInfo();

	PayBillsQueue.ServeNextClient();
	cout << "\nPay Bills Queue Info After Serving Tow Client : \n";
	PayBillsQueue.PrintInfo();

	SubscriptionsQueue.IssueTicket();
	SubscriptionsQueue.IssueTicket();
	SubscriptionsQueue.IssueTicket();
	SubscriptionsQueue.IssueTicket();
	SubscriptionsQueue.IssueTicket();
	cout << "\nSubscriptions Queue Info : \n";
	SubscriptionsQueue.PrintInfo();
	SubscriptionsQueue.PrintTicketsLineRTL();
	SubscriptionsQueue.PrintTicketLineLTR();
	SubscriptionsQueue.PrintAllTickets();

	SubscriptionsQueue.ServeNextClient();
	cout << "\nSubscriptions Queue Info After Serving One Client : \n";
	SubscriptionsQueue.PrintInfo();

	SubscriptionsQueue.ServeNextClient();
	cout << "\nSubscriptions Queue Info After Serving Tow Client : \n";
	SubscriptionsQueue.PrintInfo();

}

