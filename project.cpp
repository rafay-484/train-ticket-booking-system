#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <algorithm>
using namespace std;

class Passenger
{
private:
    string name;
    int age;
    string seatNumber;

public:
    Passenger(string n, int a, string seat) : name(n), age(a), seatNumber(seat) {}

    string getName() const
    {
        return name;
    }

    int getAge() const
    {
        return age;
    }

    string getSeatNumber() const
    {
        return seatNumber;
    }
};

class Train
{
private:
    struct BookedTicket
    {
        string passengerName;
        int passengerAge;
        int classChoice;
        string seatNumber;
        double fare;

        BookedTicket(string name, int age, int choice, string seat, double fare)
            : passengerName(name), passengerAge(age), classChoice(choice), seatNumber(seat), fare(fare) {}
    };

protected:
    string name;
    int number;
    string departureTime;
    string source;
    string destination;
    double baseFare;
    int totalSeats;
    int firstClassSeats;
    int secondClassSeats;
    int thirdClassSeats;
    vector<BookedTicket> bookedTickets;

public:
    Train()
    {
        name = "";
        number = 0;
        departureTime = "";
        source = "";
        destination = "";
        baseFare = 0.0;
        totalSeats = 0;
        firstClassSeats = 0;
        secondClassSeats = 0;
        thirdClassSeats = 0;
    }

    Train(string n, int num, string depTime, string src, string dest, double fare)
    {
        name = n;
        number = num;
        departureTime = depTime;
        source = src;
        destination = dest;
        baseFare = fare;
        totalSeats = 500;
        firstClassSeats = 100;
        secondClassSeats = 200;
        thirdClassSeats = 200;
    }

    Train(const Train& other)
    {
        name = other.name;
        number = other.number;
        departureTime = other.departureTime;
        source = other.source;
        destination = other.destination;
        baseFare = other.baseFare;
        totalSeats = other.totalSeats;
        firstClassSeats = other.firstClassSeats;
        secondClassSeats = other.secondClassSeats;
        thirdClassSeats = other.thirdClassSeats;
        bookedTickets = other.bookedTickets;
    }

    virtual ~Train() {}

    void displaySchedule()
    {
        cout << "Train Name: " << name << endl;
        cout << "Train Number: " << number << endl;
        cout << "Departure Time: " << departureTime << endl;
        cout << "Source: " << source << endl;
        cout << "Destination: " << destination << endl;
        cout << "Total Seats: " << totalSeats << endl;
        cout << "First Class Seats: " << firstClassSeats << endl;
        cout << "Second Class Seats: " << secondClassSeats << endl;
        cout << "Third Class Seats: " << thirdClassSeats << endl;
    }

    void bookTicket()
    {
        string passengerName;
        int passengerAge;
        int classChoice;
        int ticketCount;

        cout << "\nEnter the number of tickets to book: ";
        cin >> ticketCount;

        double totalFare = 0.0;
        for (int i = 0; i < ticketCount; i++)
        {
            cout << "\nPassenger Details for Ticket " << (i + 1) << ":" << endl;
            cout << "Name: ";
            cin.ignore();
            getline(cin, passengerName);
            cout << "Age: ";
            cin >> passengerAge;
            cout << "Class: " << endl;
            cout << "1. First Class" << endl;
            cout << "2. Second Class" << endl;
            cout << "3. Third Class" << endl;
            cout << "Enter the class choice: ";
            cin >> classChoice;

            string seatNumber = assignSeat(classChoice);
            if (seatNumber != "")
            {
                Passenger passenger(passengerName, passengerAge, seatNumber);
                double fare = calculateFare(passenger, classChoice);
                cout << "Ticket booked successfully! Seat Number: " << seatNumber << endl;
                cout << "Fare: " << fare << endl;
                totalFare += fare;
                displayTicketDetails(passenger, fare);

                // Store the booked ticket information
                bookedTickets.push_back(BookedTicket(passengerName, passengerAge, classChoice, seatNumber, fare));
            }
            else
            {
                cout << "No seats available in the selected class." << endl;
            }
        }

        if (ticketCount > 1)
        {
            cout << "Total Fare for " << ticketCount << " tickets: " << totalFare << endl;
        }
    }

    void cancelTicket()
    {
        string seatNumber;
        cout << "Enter the seat number of the ticket to cancel: ";
        cin.ignore();
        getline(cin, seatNumber);

        // Find the booked ticket with the given seat number
        auto it = find_if(bookedTickets.begin(), bookedTickets.end(), [seatNumber](const BookedTicket& ticket) 
		{
            return ticket.seatNumber == seatNumber;
        });

        double refundAmount = 0.0;

        if (it != bookedTickets.end())
        {
            refundAmount = it->fare / 2;

            // Update the seat count and remove the booked ticket
            switch (it->classChoice)
            {
                case 1:
                    firstClassSeats++;
                    break;
                case 2:
                    secondClassSeats++;
                    break;
                case 3:
                    thirdClassSeats++;
                    break;
            }

            bookedTickets.erase(it);
            cout << "Ticket canceled for seat number: " << seatNumber << endl;
            cout << "Refund amount: " << refundAmount << endl;

            int ticketCount = 1; // Assuming cancellation of one ticket
            if (ticketCount > 1)
            {
                double totalRefund = refundAmount * ticketCount;
                cout << "Total Refund for " << ticketCount << " tickets: " << totalRefund << endl;
            }
        }
        else
        {
            cout << "Invalid seat number or ticket not found!" << endl;
        }
    }

private:
    string assignSeat(int classChoice)
    {
        if (classChoice == 1 && firstClassSeats > 0)
        {
            firstClassSeats--;
            return "First Class-" + to_string(101 - firstClassSeats);
        }
        else if (classChoice == 2 && secondClassSeats > 0)
        {
            secondClassSeats--;
            return "Second Class-" + to_string(201 - secondClassSeats);
        }
        else if (classChoice == 3 && thirdClassSeats > 0)
        {
            thirdClassSeats--;
            return "Third Class-" + to_string(301 - thirdClassSeats);
        }
        else
        {
            return "";
        }
    }

    double calculateFare(const Passenger& passenger, int classChoice)
    {
        double fare = baseFare;

        if (classChoice == 1)
        {
            fare *= 1.5;
        }
        else if (classChoice == 3)
        {
            fare *= 0.75;
        }

        if (passenger.getAge() <= 12 || passenger.getAge() >= 60)
        {
            fare *= 0.80;
        }

        return fare;
    }

    void displayTicketDetails(const Passenger& passenger, double fare)
    {
        cout << "\nTicket Details:" << endl;
        cout << "Passenger Name: " << passenger.getName() << endl;
        cout << "Passenger Age: " << passenger.getAge() << endl;
        cout << "Seat Number: " << passenger.getSeatNumber() << endl;
        cout << "Fare: " << fare << endl;
    }
};

class Schedule
{
private:
    Train* trains[10];

public:
    Schedule()
    {
        // Initializing the train schedule
        trains[0] = new Train("Karachi Express", 1, "09:00 AM", "Karachi", "Lahore", 1000.0);
        trains[1] = new Train("Green Line", 2, "10:30 AM", "Islamabad", "Karachi", 1500.0);
        trains[2] = new Train("Bolan Mail", 3, "08:45 PM", "Quetta", "Lahore", 800.0);
        trains[3] = new Train("Khyber Mail", 4, "06:15 PM", "Peshawar", "Karachi", 1200.0);
        trains[4] = new Train("Sukkur Express", 5, "11:20 AM", "Sukkur", "Lahore", 900.0);
        trains[5] = new Train("Babu Express", 6, "03:40 PM", "Multan", "Rawalpindi", 600.0);
        trains[6] = new Train("Awam Express", 7, "02:00 PM", "Faisalabad", "Karachi", 1100.0);
        trains[7] = new Train("Sialkot Express", 8, "05:10 PM", "Sialkot", "Lahore", 700.0);
        trains[8] = new Train("Shalimar Express", 9, "07:30 PM", "Lahore", "Karachi", 1300.0);
        trains[9] = new Train("Hazara Express", 10, "01:50 PM", "Abbottabad", "Rawalpindi", 500.0);
    }

    ~Schedule()
    {
        for (int i = 0; i < 10; i++)
        {
            delete trains[i];
        }
    }

    void displaySchedule()
    {
        for (int i = 0; i < 10; i++)
        {
            cout << "\nTrain " << (i + 1) << " Schedule:" << endl;
            trains[i]->displaySchedule();
        }
    }

    void bookTicket(int trainNumber)
    {
        if (trainNumber >= 1 && trainNumber <= 10)
        {
            trains[trainNumber - 1]->bookTicket();
        }
        else
        {
            cout << "Invalid train number!" << endl;
        }
    }

    void cancelTicket(int trainNumber)
    {
        if (trainNumber >= 1 && trainNumber <= 10)
        {
            trains[trainNumber - 1]->cancelTicket();
        }
        else
        {
            cout << "Invalid train number!" << endl;
        }
    }
};

int main()
{
    Schedule schedule;

    cout << "Welcome to the Train Ticket Booking System!" << endl;

    while (true)
    {
        cout << "\nMenu:" << endl;
        cout << "1. Display Train Schedule" << endl;
        cout << "2. Book a Ticket" << endl;
        cout << "3. Cancel a Ticket" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice: ";

        int choice;
        cin >> choice;

        if (choice == 1)
        {
            schedule.displaySchedule();
        }
        else if (choice == 2)
        {
            int trainNumber;
            cout << "Enter the train number: ";
            cin >> trainNumber;
            schedule.bookTicket(trainNumber);
        }
        else if (choice == 3)
        {
            int trainNumber;
            cout << "Enter the train number: ";
            cin >> trainNumber;
            schedule.cancelTicket(trainNumber);
        }
        else if (choice == 4)
        {
            cout << "Thank you for using the Railway Management System! Goodbye!" << endl;
            break;
        }
        else
        {
            cout << "Invalid choice! Please try again." << endl;
        }
    }

    return 0;
}
