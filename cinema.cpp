
#include <iostream>
#include <vector>
#include <string>
#include <limits>
using namespace std;


class Movie {
private:
    int movieID;
    string movieName;
    string timings[3];
    double price;

public:
    Movie(int id, string name, string t1,
          string t2, string t3, double p) {

        movieID = id;
        movieName = name;
        timings[0] = t1;
        timings[1] = t2;
        timings[2] = t3;
        price = p;
    }

    int getID() {
        return movieID;
    }

    string getName() {
        return movieName;
    }

    string getTiming(int index) {
        return timings[index];
    }

    double getPrice() {
        return price;
    }

    void displayMovie() {
        cout << "\nMovie ID: " << movieID;
        cout << "\nMovie Name: " << movieName;
        cout << "\nShow Timings: ";

        for (int i = 0; i < 3; i++) {
            cout << timings[i] << "  ";
        }

        cout << "\nTicket Price: $" << price << endl;
    }
};



class Person {
protected:
    string name;
    string phone;
    int age;

public:
    Person() {
        name = "";
        phone = "";
        age = 0;
    }

    virtual void displayDetails() {
        cout << "\nCustomer Name: " << name;
        cout << "\nPhone Number: " << phone;
        cout << "\nAge: " << age << endl;
    }

    virtual ~Person() {}
};



class Customer : public Person {
public:

    void enterDetails() {

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "\nEnter your full name: ";
        getline(cin, name);

        cout << "Enter your phone number: ";
        getline(cin, phone);

        cout << "Enter your age: ";
        cin >> age;

        while (age <= 0 || age > 120) {
            cout << "Please enter a valid age: ";
            cin >> age;
        }
    }

    void displayDetails() override {
        Person::displayDetails();
    }
};




class Seat {
private:
    int seatNumber;

public:
    Seat(int number) {
        seatNumber = number;
    }

    int getSeatNumber() {
        return seatNumber;
    }
};



class Ticket {
private:
    int ticketID;
    int movieID;
    int showIndex;
    int hallNumber;
    int seatNumber;

    Customer customer;

    double price;
    string paymentMethod;

public:

    Ticket(int id, int mid, int show,
           int hall, int seat, Customer c,
           double p, string payment) {

        ticketID = id;
        movieID = mid;
        showIndex = show;
        hallNumber = hall;
        seatNumber = seat;

        customer = c;

        price = p;
        paymentMethod = payment;
    }

    int getMovieID() const {
        return movieID;
    }

    int getShowIndex() const {
        return showIndex;
    }

    int getHallNumber() const {
        return hallNumber;
    }

    int getSeatNumber() const {
        return seatNumber;
    }

    void displayTicket(Movie movie) {

        cout << "\n\n";
        cout << "========================================\n";
        cout << "          MEHDI CINEMA TICKET           \n";
        cout << "========================================\n";

        cout << "\nTicket ID: " << ticketID;

        customer.displayDetails();

        cout << "\nMovie: " << movie.getName();
        cout << "\nShow Timing: " << movie.getTiming(showIndex);

        cout << "\nCinema Hall: " << hallNumber;
        cout << "\nSeat Number: " << seatNumber;

        cout << "\nTicket Price: $" << price;

        cout << "\nPayment Method: " << paymentMethod;

        if (paymentMethod == "Online") {
            cout << "\nPayment Status: Demo payment confirmed";
        }
        else {
            cout << "\nPayment Status: Pay at ticket counter";
        }

        cout << "\n\n========================================\n";
        cout << "       THANK YOU FOR BOOKING!           \n";
        cout << "          ENJOY YOUR MOVIE!             \n";
        cout << "========================================\n";
    }
};



class CinemaHall {
private:
    int hallNumber;
    vector<Seat> seats;

public:

    CinemaHall(int number) {

        hallNumber = number;

        for (int i = 1; i <= 25; i++) {
            seats.push_back(Seat(i));
        }
    }

    int getHallNumber() {
        return hallNumber;
    }

    void displaySeats(int movieID, int showIndex,
                      const vector<Ticket>& tickets) {

        cout << "\n========== AVAILABLE SEATS ==========\n\n";

        for (int i = 0; i < seats.size(); i++) {

            int seatNumber = seats[i].getSeatNumber();
            bool booked = false;

            for (int j = 0; j < tickets.size(); j++) {

                if (tickets[j].getMovieID() == movieID &&
                    tickets[j].getShowIndex() == showIndex &&
                    tickets[j].getHallNumber() == hallNumber &&
                    tickets[j].getSeatNumber() == seatNumber) {

                    booked = true;
                    break;
                }
            }

            if (booked) {
                cout << "[ X ] ";
            }
            else {
                cout << "[ " << seatNumber << " ] ";
            }

            if ((i + 1) % 5 == 0) {
                cout << endl;
            }
        }

        cout << "\n[X] = Booked Seat";
        cout << "\n=====================================\n";
    }
};


class CinemaSystem {
private:

    vector<Movie> movies;
    vector<CinemaHall> halls;
    vector<Ticket> tickets;

    int nextTicketID;

public:

    CinemaSystem() {

        nextTicketID = 1001;


        movies.push_back(Movie(
            1, "Avengers: Doomsday",
            "10:00 AM", "2:00 PM", "7:00 PM", 15));

        movies.push_back(Movie(
            2, "Dune: Part Three",
            "11:00 AM", "3:00 PM", "8:00 PM", 14));

        movies.push_back(Movie(
            3, "GOAT",
            "10:30 AM", "1:30 PM", "6:00 PM", 12));

        movies.push_back(Movie(
            4, "Full Premise (Horror)",
            "12:00 PM", "4:00 PM", "9:00 PM", 10));

        movies.push_back(Movie(
            5, "Fast X",
            "11:30 AM", "3:30 PM", "8:30 PM", 13));


       

        halls.push_back(CinemaHall(1));
        halls.push_back(CinemaHall(2));
        halls.push_back(CinemaHall(3));
    }


    // DISPLAY MOVIES

    void displayMovies() {

        cout << "\n========================================\n";
        cout << "          AVAILABLE MOVIES              \n";
        cout << "========================================\n";

        for (int i = 0; i < movies.size(); i++) {

            cout << "\n" << i + 1 << ". ";
            movies[i].displayMovie();

            cout << "----------------------------------------\n";
        }
    }


    

    void bookTicket() {

        int movieChoice;
        int timingChoice;
        int hallChoice;
        int seatChoice;

        

        displayMovies();

        cout << "\nPlease select a movie (1-5): ";
        cin >> movieChoice;

        if (movieChoice < 1 || movieChoice > 5) {
            cout << "\nInvalid movie selection.\n";
            return;
        }

        Movie selectedMovie = movies[movieChoice - 1];


      

        cout << "\nAvailable Show Timings:\n";

        for (int i = 0; i < 3; i++) {
            cout << i + 1 << ". "
                 << selectedMovie.getTiming(i) << endl;
        }

        cout << "\nPlease select a show timing (1-3): ";
        cin >> timingChoice;

        if (timingChoice < 1 || timingChoice > 3) {
            cout << "\nInvalid show timing.\n";
            return;
        }

        timingChoice--;



        cout << "\n========== CINEMA HALLS ==========\n";

        cout << "1. Cinema Hall 1\n";
        cout << "2. Cinema Hall 2\n";
        cout << "3. Cinema Hall 3\n";

        cout << "\nPlease select a cinema hall (1-3): ";
        cin >> hallChoice;

        if (hallChoice < 1 || hallChoice > 3) {
            cout << "\nInvalid cinema hall selection.\n";
            return;
        }


        

        halls[hallChoice - 1].displaySeats(
            selectedMovie.getID(),
            timingChoice,
            tickets
        );


        

        cout << "\nPlease select your seat number (1-25): ";
        cin >> seatChoice;

        if (seatChoice < 1 || seatChoice > 25) {
            cout << "\nInvalid seat number.\n";
            return;
        }


        

        for (int i = 0; i < tickets.size(); i++) {

            if (tickets[i].getMovieID() == movieChoice &&
                tickets[i].getShowIndex() == timingChoice &&
                tickets[i].getHallNumber() == hallChoice &&
                tickets[i].getSeatNumber() == seatChoice) {

                cout << "\nThis seat has already been booked.\n";
                cout << "Please start a new booking to select another seat.\n";
                return;
            }
        }


       

        Customer customer;

        cout << "\n========== CUSTOMER INFORMATION ==========\n";

        customer.enterDetails();


        // STEP 7: DISPLAY PRICE

        cout << "\n========== BOOKING SUMMARY ==========\n";

        cout << "\nMovie: " << selectedMovie.getName();
        cout << "\nTiming: " << selectedMovie.getTiming(timingChoice);
        cout << "\nCinema Hall: " << hallChoice;
        cout << "\nSeat Number: " << seatChoice;
        cout << "\nTicket Price: $" << selectedMovie.getPrice();


      

        int paymentChoice;
        string paymentMethod;

        cout << "\n\n========== PAYMENT OPTIONS ==========\n";

        cout << "\n1. Online Payment (Demo)";
        cout << "\n2. Pay at Ticket Counter";

        cout << "\n\nPlease select your payment method (1-2): ";
        cin >> paymentChoice;

        if (paymentChoice == 1) {

            paymentMethod = "Online";

            cout << "\nDemo online payment successful.\n";
            cout << "No actual financial transaction has been made.\n";
        }

        else if (paymentChoice == 2) {

            paymentMethod = "At Ticket Counter";

            cout << "\nPlease complete your payment at the ticket counter.\n";
        }

        else {

            cout << "\nInvalid payment selection.\n";
            return;
        }


        

        Ticket newTicket(
            nextTicketID,
            selectedMovie.getID(),
            timingChoice,
            hallChoice,
            seatChoice,
            customer,
            selectedMovie.getPrice(),
            paymentMethod
        );

        tickets.push_back(newTicket);

        nextTicketID++;


       

        tickets.back().displayTicket(selectedMovie);
    }



    void mainMenu() {

        int choice;

        do {

            cout << "\n\n";
            cout << "========================================\n";
            cout << "          WELCOME TO MEHDI CINEMA       \n";
            cout << "========================================\n";

            cout << "\n1. View Available Movies";
            cout << "\n0. Exit";

            cout << "\n\nPlease enter your choice: ";
            cin >> choice;

            switch (choice) {

                case 1:
                    bookingMenu();
                    break;

                case 0:
                    cout << "\nThank you for visiting Mehdi Cinema.\n";
                    cout << "We look forward to welcoming you again!\n";
                    break;

                default:
                    cout << "\nInvalid selection. Please try again.\n";
            }

        } while (choice != 0);
    }


   

    void bookingMenu() {

        int choice;

        do {

            bookTicket();

            cout << "\n\n========== WHAT WOULD YOU LIKE TO DO? ==========\n";

            cout << "\n1. Book Another Ticket";
            cout << "\n2. Return to Main Menu";
            cout << "\n3. Exit";

            cout << "\n\nPlease enter your choice: ";
            cin >> choice;

            if (choice == 1) {
                continue;
            }

            else if (choice == 2) {
                return;
            }

            else if (choice == 3) {
                cout << "\nThank you for visiting Mehdi Cinema.\n";
                exit(0);
            }

            else {
                cout << "\nInvalid selection. Returning to main menu.\n";
                return;
            }

        } while (true);
    }
};




int main() {

    CinemaSystem cinema;

    cinema.mainMenu();

    return 0;
}
