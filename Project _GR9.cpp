//====================================================
// HOTEL RESERVATION MANAGEMENT SYSTEM
// PART 1 : STRUCTURE, CLASSES & LINKED LIST
//====================================================

#include<iostream>
#include<fstream>
#include<iomanip>
#include<string>
#include<cstring>

using namespace std;

//====================================================
// STRUCT ROOM
//====================================================

struct Room
{
    friend void displayRoomInfo(Room& r);

    int roomID;
    char roomType[30];
    double roomPrice;
    bool available;
};

//====================================================
// STRUCT RESERVATION
//====================================================

struct Reservation
{
    friend void displayReservationInfo(Reservation& r);
    friend void printReceipt(Reservation& r);

    int bookingID;
    int customerID;
    int roomID;
    char checkInDate[20];
    char checkOutDate[20];
    double totalPrice;
};

//====================================================
// LINKED LIST NODE
//====================================================

struct ReservationNode
{
    Reservation data;
    ReservationNode* next;
};

struct QueueNode
{
    string customerName;
    QueueNode* next;
};

struct StackNode
{
    int bookingID;
    StackNode* next;
};

//====================================================
// BASE CLASS USER
//====================================================

class User
{
protected:
    int userID;
    string username;
    string password;

public:

    User()
    {
        userID = 0;
        username = "";
        password = "";
    }

    User(int id,string user,string pass)
    {
        userID = id;
        username = user;
        password = pass;
    }

    virtual void display()
    {
        cout<<"User ID : "<<userID<<endl;
        cout<<"Username : "<<username<<endl;
    }

    virtual ~User()
    {
    }
};

//====================================================
// BASE CLASS ROOM MANAGEMENT
//====================================================

class RoomManagement
{
protected:

    Room room[100];
    int roomCount;

public:

    RoomManagement()
    {
        roomCount = 0;
    }

    void loadRooms();
    void displayRooms();
    void addRoom();
    void editRoom();
    void deleteRoom();
    void searchRoomType();
    void searchRoomPrice();
    void availableRooms(); 
    
    virtual void displayRoom()
    {
        cout<<"Room Management"<<endl;
    }

    virtual ~RoomManagement()
    {
    }
};

//====================================================
// CUSTOMER CLASS
//====================================================

class Customer : public User
{
private:
    string phoneNumber;
    
public:

    Customer() : User()
    {
    }

    void registerCustomer();

    bool login();

    void makeReservation();

    void cancelReservation();

    void viewReservation();

    void display();
    
    void updateProfile();

    void changePassword();

    void deleteAccount();

    ~Customer()
    {
    }
};

//====================================================
// ADMIN CLASS
//====================================================

class Admin : public User
{
    friend void generateSummary(Admin& a);

public:

    Admin() : User()
    {
    }

    bool login();

    void addRoom();

    void updateRoom();

    void deleteRoom();

    void generateReport();

    void dashboard();

    void display();
    
    void viewProfile();

    void changePassword();

    void searchCustomer();

    void viewAllCustomers();

    void deleteCustomer();

    ~Admin()
    {
    }
};

class WaitingQueue
{
private:

    QueueNode* front;
    QueueNode* rear;

public:

    WaitingQueue()
    {
        front = NULL;
        rear = NULL;
    }

    void enqueue();
    void dequeue();
    void displayQueue();

    ~WaitingQueue();
};

class CancelStack
{
private:

    StackNode* top;

public:

    CancelStack()
    {
        top = NULL;
    }

    void push(int bookingID);

    void pop();

    void display();

    ~CancelStack();
};

//====================================================
// RESERVATION MANAGER
//====================================================

class ReservationManager : public RoomManagement
{
private:

    ReservationNode* head;

public:

    ReservationManager()
    {
        head = NULL;
    }

    void addReservation();

    void displayReservation();

    void deleteReservation();

    void searchReservation();
    
    void updateReservation();

    void searchByCustomerID();

    void bookingHistory();
    
    void binarySearchReservation();

    void combSortRooms();

    void heapSortReservations();
    
    void generateReport();

    void printBookingReceipt();
    
    void dashboard();
    
    void receiptHistory();
    
    void monthlyRevenue();

    void reservationStatistics();

    void highestBooking();

    void lowestBooking();
    
    void customerFeedback();

    void aboutSystem();
    
    void heapify(
       Reservation arr[],
       int n,
       int i
    );

    void sortReservation();

    ReservationNode* getHead()
    {
        return head;
    }

    void appendReservation(Reservation r);

    ~ReservationManager();
};

void WaitingQueue::enqueue()
{
    QueueNode* newNode = new QueueNode;

    cout<<"\nCustomer Name : ";
    cin>>newNode->customerName;

    newNode->next = NULL;

    if(rear == NULL)
    {
        front = rear = newNode;
    }
    else
    {
        rear->next = newNode;
        rear = newNode;
    }

    cout<<"\nCustomer Added To Waiting List"<<endl;
}

void WaitingQueue::dequeue()
{
    if(front == NULL)
    {
        cout<<"\nWaiting List Empty"<<endl;
        return;
    }

    QueueNode* temp = front;

    cout<<"\nRemoved : "
        <<front->customerName
        <<endl;

    front = front->next;

    delete temp;

    if(front == NULL)
        rear = NULL;
}

void WaitingQueue::displayQueue()
{
    QueueNode* temp = front;

    cout<<"\n===== WAITING LIST ====="<<endl;

    while(temp != NULL)
    {
        cout<<temp->customerName<<endl;

        temp = temp->next;
    }
}

WaitingQueue::~WaitingQueue()
{
    while(front != NULL)
    {
        QueueNode* temp = front;

        front = front->next;

        delete temp;
    }
}

void CancelStack::push(int bookingID)
{
    StackNode* newNode = new StackNode;

    newNode->bookingID = bookingID;

    newNode->next = top;

    top = newNode;
}

void CancelStack::pop()
{
    if(top == NULL)
    {
        cout<<"\nStack Empty"<<endl;
        return;
    }

    StackNode* temp = top;

    top = top->next;

    delete temp;
}

void CancelStack::display()
{
    StackNode* temp = top;

    cout<<"\n===== CANCEL HISTORY ====="<<endl;

    while(temp != NULL)
    {
        cout<<"Booking ID : "
            <<temp->bookingID
            <<endl;

        temp = temp->next;
    }
}

CancelStack::~CancelStack()
{
    while(top != NULL)
    {
        StackNode* temp = top;

        top = top->next;

        delete temp;
    }
}

//====================================================
// FRIEND FUNCTIONS
//====================================================

void displayRoomInfo(Room& r);

void displayReservationInfo(Reservation& r);

void printReceipt(Reservation& r);

void generateSummary(Admin& a);

//====================================================
// CUSTOMER FUNCTIONS
//====================================================

void Customer::registerCustomer()
{
    ofstream file("Customer.txt",ios::app);

    int id;
    string user;
    string pass;
    string phone;

    cout<<"\n===== CUSTOMER REGISTRATION ====="<<endl;

    cout<<"Customer ID : ";
    cin>>id;

    cout<<"Username : ";
    cin>>user;

    cout<<"Password : ";
    cin>>pass;
    
    cout<<"Phone Number : ";
    cin>>phone;

    file<<id<<" "
    <<user<<" "
    <<pass<<" "
    <<phone
    <<endl;
    
    try
{
    if(id <= 0)
    {
        throw id;
    }
}
catch(...)
{
    cout<<"\nInvalid Customer ID"
        <<endl;

    return;
}

    file.close();

    cout<<"\nRegistration Successful"<<endl;
}

bool Customer::login()
{
    ifstream file("Customer.txt");

    int id;
    string user;
    string pass;
    string phone;

    string inputUser;
    string inputPass;

    cout<<"\n===== CUSTOMER LOGIN ====="<<endl;

    cout<<"Username : ";
    cin>>inputUser;

    cout<<"Password : ";
    cin>>inputPass;

    while(file>>id>>user>>pass>>phone)
    {
        if(user == inputUser &&
           pass == inputPass)
        { 
           userID = id;
           username = user;
           password = pass;
           phoneNumber = phone;

           cout<<"\nLogin Successful"<<endl;

            file.close();

            return true;
        }
    }

    file.close();

    cout<<"\nInvalid Login"<<endl;

    return false;
}

void Customer::display()
{
    if(userID == 0)
    {
        cout<<"\nPlease Login First"<<endl;
        return;
    }

    cout<<"\n===== CUSTOMER PROFILE ====="<<endl;
    cout<<"Customer ID : "<<userID<<endl;
    cout<<"Username    : "<<username<<endl;
    cout<<"Phone Number: "<<phoneNumber<<endl;
}

void Customer::updateProfile()
{
    ifstream file("Customer.txt");

    ofstream temp("temp.txt");

    int id;
    string user;
    string pass;
    string phone;

    cout<<"\nNew Phone Number : ";

    string newPhone;

    cin>>newPhone;

    while(file>>id>>user>>pass>>phone)
    {
        if(id == userID)
        {
            phone = newPhone;

            phoneNumber = newPhone;
        }

        temp<<id<<" "
            <<user<<" "
            <<pass<<" "
            <<phone
            <<endl;
    }

    file.close();
    temp.close();

    remove("Customer.txt");
    rename("temp.txt","Customer.txt");

    cout<<"\nProfile Updated"<<endl;
}

void Customer::changePassword()
{
    ifstream file("Customer.txt");

    ofstream temp("temp.txt");

    int id;
    string user;
    string pass;
    string phone;

    string newPass;

    cout<<"\nNew Password : ";

    cin>>newPass;

    while(file>>id>>user>>pass>>phone)
    {
        if(id == userID)
        {
            pass = newPass;

            password = newPass;
        }

        temp<<id<<" "
            <<user<<" "
            <<pass<<" "
            <<phone
            <<endl;
    }

    file.close();
    temp.close();

    remove("Customer.txt");
    rename("temp.txt","Customer.txt");

    cout<<"\nPassword Changed"<<endl;
}

void Customer::deleteAccount()
{
    ifstream file("Customer.txt");

    ofstream temp("temp.txt");

    int id;
    string user;
    string pass;
    string phone;

    bool found = false;

    while(file>>id>>user>>pass>>phone)
    {
        if(id == userID)
        {
            found = true;

            continue;
        }

        temp<<id<<" "
            <<user<<" "
            <<pass<<" "
            <<phone
            <<endl;
    }

    file.close();
    temp.close();

    remove("Customer.txt");
    rename("temp.txt","Customer.txt");

    if(found)
    {
        cout<<"\nAccount Deleted"<<endl;
    }
    else
    {
        cout<<"\nAccount Not Found"<<endl;
    }
}

void Customer::makeReservation()
{
    cout<<"\nReservation Function"<<endl;
}

void Customer::cancelReservation()
{
    cout<<"\nCancel Reservation Function"<<endl;
}

void Customer::viewReservation()
{
    cout<<"\nView Reservation Function"<<endl;
}

//====================================================
// ADMIN LOGIN
//====================================================

bool Admin::login()
{
    ifstream file("Admin.txt");

    int id;
    string user;
    string pass;

    string inputUser;
    string inputPass;

    cout<<"\n===== ADMIN LOGIN ====="<<endl;

    cout<<"Username : ";
    cin>>inputUser;

    cout<<"Password : ";
    cin>>inputPass;

    while(file>>id>>user>>pass)
    {
        if(user == inputUser &&
           pass == inputPass)
        {
            userID = id;
            username = user;
            password = pass;

            cout<<"\nAdmin Login Successful"<<endl;

            file.close();

            return true;
        }
    }

    file.close();

    cout<<"\nInvalid Admin Login"<<endl;

    return false;
}

void Admin::display()
{
    cout<<"\n===== ADMIN PROFILE ====="<<endl;

    cout<<"Admin ID : "<<userID<<endl;
    cout<<"Username : "<<username<<endl;
}

void Admin::viewProfile()
{
    cout<<"\n===== ADMIN PROFILE ====="
        <<endl;

    cout<<"Admin ID : "
        <<userID
        <<endl;

    cout<<"Username : "
        <<username
        <<endl;
}

void Admin::changePassword()
{
    ifstream file("Admin.txt");

    ofstream temp("temp.txt");

    int id;

    string user;
    string pass;

    string newPass;

    cout<<"\nNew Password : ";

    cin>>newPass;

    while(file>>id>>user>>pass)
    {
        if(id == userID)
        {
            pass = newPass;
        }

        temp<<id<<" "
            <<user<<" "
            <<pass
            <<endl;
    }

    file.close();
    temp.close();

    remove("Admin.txt");
    rename("temp.txt","Admin.txt");

    cout<<"\nPassword Changed"
        <<endl;
}

void Admin::viewAllCustomers()
{
    ifstream file("Customer.txt");

    int id;

    string user;
    string pass;
    string phone;

    cout<<"\n===== CUSTOMER LIST ====="
        <<endl;

    while(file>>id>>user>>pass>>phone)
    {
        cout<<"ID : "
            <<id
            <<endl;

        cout<<"Username : "
            <<user
            <<endl;

        cout<<"Phone : "
            <<phone
            <<endl;

        cout<<"----------------"
            <<endl;
    }

    file.close();
}

void Admin::searchCustomer()
{
    ifstream file("Customer.txt");

    int searchID;

    cout<<"\nEnter Customer ID : ";

    cin>>searchID;

    int id;

    string user;
    string pass;
    string phone;

    bool found = false;

    while(file>>id>>user>>pass>>phone)
    {
        if(id == searchID)
        {
            found = true;

            cout<<"\nCustomer Found"
                <<endl;

            cout<<"Username : "
                <<user
                <<endl;

            cout<<"Phone : "
                <<phone
                <<endl;
        }
    }

    if(!found)
    {
        cout<<"\nCustomer Not Found"
            <<endl;
    }

    file.close();
}

void Admin::deleteCustomer()
{
    ifstream file("Customer.txt");

    ofstream temp("temp.txt");

    int deleteID;

    cout<<"\nEnter Customer ID : ";

    cin>>deleteID;

    int id;

    string user;
    string pass;
    string phone;

    bool found = false;

    while(file>>id>>user>>pass>>phone)
    {
        if(id == deleteID)
        {
            found = true;

            continue;
        }

        temp<<id<<" "
            <<user<<" "
            <<pass<<" "
            <<phone
            <<endl;
    }

    file.close();
    temp.close();

    remove("Customer.txt");
    rename("temp.txt","Customer.txt");

    if(found)
    {
        cout<<"\nCustomer Deleted"
            <<endl;
    }
    else
    {
        cout<<"\nCustomer Not Found"
            <<endl;
    }
}

//====================================================
// RESERVATION MANAGER FUNCTIONS
//====================================================

void ReservationManager::appendReservation(Reservation r)
{
    ReservationNode* newNode = new ReservationNode;

    newNode->data = r;
    newNode->next = NULL;

    if(head == NULL)
    {
        head = newNode;
    }
    else
    {
        ReservationNode* temp = head;

        while(temp->next != NULL)
        {
            temp = temp->next;
        }

        temp->next = newNode;
    }
}

void ReservationManager::addReservation()
{
    Reservation r;

    cout<<"\n===== ADD RESERVATION ====="<<endl;

    cout<<"Booking ID : ";
    cin>>r.bookingID;

    cout<<"Customer ID : ";
    cin>>r.customerID;

    cout<<"Room ID : ";
    cin>>r.roomID;

    cout<<"Check In Date : ";
    cin>>r.checkInDate;

    cout<<"Check Out Date : ";
    cin>>r.checkOutDate;

    cout<<"Total Price : ";
    cin>>r.totalPrice;

    appendReservation(r);

    ofstream file("Booking.txt",ios::app);

    file<<r.bookingID<<" "
        <<r.customerID<<" "
        <<r.roomID<<" "
        <<r.checkInDate<<" "
        <<r.checkOutDate<<" "
        <<r.totalPrice
        <<endl;
        
    try
   {
        if(r.totalPrice <= 0)
       {
            throw r.totalPrice;
       }
   }
        catch(...)
        {
        cout<<"\nInvalid Total Price"
        <<endl;

        return;
        }

    file.close();

    cout<<"\nReservation Added Successfully"<<endl;
}

void ReservationManager::displayReservation()
{
    if(head == NULL)
    {
        cout<<"\nNo Reservation Found"<<endl;
        return;
    }

    ReservationNode* temp = head;

    cout<<"\n===== RESERVATION LIST ====="<<endl;

    while(temp != NULL)
    {
        cout<<"\nBooking ID : "
            <<temp->data.bookingID<<endl;

        cout<<"Customer ID : "
            <<temp->data.customerID<<endl;

        cout<<"Room ID : "
            <<temp->data.roomID<<endl;

        cout<<"Check In : "
            <<temp->data.checkInDate<<endl;

        cout<<"Check Out : "
            <<temp->data.checkOutDate<<endl;

        cout<<"Total Price : RM"
            <<temp->data.totalPrice<<endl;

        temp = temp->next;
    }
}

void ReservationManager::deleteReservation()
{
    int bookingID;

    cout<<"\nEnter Booking ID To Delete : ";
    cin>>bookingID;

    ReservationNode* temp = head;
    ReservationNode* prev = NULL;

    while(temp != NULL)
    {
        if(temp->data.bookingID == bookingID)
        {
            if(prev == NULL)
            {
                head = temp->next;
            }
            else
            {
                prev->next = temp->next;
            }
            
            delete temp;

            cout<<"\nReservation Deleted"<<endl;

            return;
        }

        prev = temp;
        temp = temp->next;
    }

    cout<<"\nBooking Not Found"<<endl;
}

void ReservationManager::searchReservation()
{
    int bookingID;

    cout<<"\nEnter Booking ID : ";
    cin>>bookingID;

    ReservationNode* temp = head;

    while(temp != NULL)
    {
        if(temp->data.bookingID == bookingID)
        {
            cout<<"\nBooking Found"<<endl;

            cout<<"Customer ID : "
                <<temp->data.customerID<<endl;

            cout<<"Room ID : "
                <<temp->data.roomID<<endl;

            return;
        }

        temp = temp->next;
    }

    cout<<"\nBooking Not Found"<<endl;
}

void ReservationManager::updateReservation()
{
    int bookingID;

    cout<<"\nEnter Booking ID To Update : ";

    cin>>bookingID;

    ReservationNode* temp = head;

    while(temp != NULL)
    {
        if(temp->data.bookingID == bookingID)
        {
            cout<<"\nNew Check In Date : ";

            cin>>temp->data.checkInDate;

            cout<<"New Check Out Date : ";

            cin>>temp->data.checkOutDate;

            cout<<"New Total Price : ";

            cin>>temp->data.totalPrice;

            cout<<"\nReservation Updated"
                <<endl;

            return;
        }

        temp = temp->next;
    }

    cout<<"\nBooking Not Found"<<endl;
}

void ReservationManager::searchByCustomerID()
{
    int customerID;

    cout<<"\nEnter Customer ID : ";

    cin>>customerID;

    ReservationNode* temp = head;

    bool found = false;

    while(temp != NULL)
    {
        if(temp->data.customerID ==
           customerID)
        {
            found = true;

            cout<<"\nBooking ID : "
                <<temp->data.bookingID
                <<endl;

            cout<<"Room ID : "
                <<temp->data.roomID
                <<endl;

            cout<<"Total Price : RM"
                <<temp->data.totalPrice
                <<endl;
        }

        temp = temp->next;
    }

    if(!found)
    {
        cout<<"\nNo Reservation Found"
            <<endl;
    }
}

void ReservationManager::bookingHistory()
{
    ifstream file("Booking.txt");

    int bookingID;
    int customerID;
    int roomID;

    string checkIn;
    string checkOut;

    double totalPrice;

    cout<<"\n===== BOOKING HISTORY ====="
        <<endl;

    while(file>>bookingID
              >>customerID
              >>roomID
              >>checkIn
              >>checkOut
              >>totalPrice)
    {
        cout<<"\nBooking ID : "
            <<bookingID
            <<endl;

        cout<<"Customer ID : "
            <<customerID
            <<endl;

        cout<<"Room ID : "
            <<roomID
            <<endl;

        cout<<"Total Price : RM"
            <<totalPrice
            <<endl;
    }

    file.close();
}



void ReservationManager::sortReservation()
{
    cout<<"\nHeap Sort Module (Part 3)"<<endl;
}

//====================================================
// BINARY SEARCH BOOKING ID
//====================================================

void ReservationManager::binarySearchReservation()
{
    if(head == NULL)
    {
        cout<<"\nNo Reservation Found"<<endl;
        return;
    }

    ReservationNode* temp = head;

    Reservation arr[100];

    int count = 0;

    while(temp != NULL)
    {
        arr[count] = temp->data;

        count++;

        temp = temp->next;
    }

    // Simple sort before Binary Search
    for(int i=0;i<count-1;i++)
    {
        for(int j=i+1;j<count;j++)
        {
            if(arr[i].bookingID > arr[j].bookingID)
            {
                Reservation swapTemp;

                swapTemp = arr[i];
                arr[i] = arr[j];
                arr[j] = swapTemp;
            }
        }
    }

    int target;

    cout<<"\nEnter Booking ID : ";
    cin>>target;

    int low = 0;
    int high = count - 1;

    bool found = false;

    while(low <= high)
    {
        int mid = (low + high) / 2;

        if(arr[mid].bookingID == target)
        {
            found = true;

            cout<<"\n===== BOOKING FOUND ====="<<endl;

            cout<<"Booking ID : "
                <<arr[mid].bookingID<<endl;

            cout<<"Customer ID : "
                <<arr[mid].customerID<<endl;

            cout<<"Room ID : "
                <<arr[mid].roomID<<endl;

            cout<<"Check In : "
                <<arr[mid].checkInDate<<endl;

            cout<<"Check Out : "
                <<arr[mid].checkOutDate<<endl;

            cout<<"Total Price : RM"
                <<arr[mid].totalPrice<<endl;

            break;
        }
        else if(arr[mid].bookingID < target)
        {
            low = mid + 1;
        }
        else
        {
            high = mid - 1;
        }
    }

    if(!found)
    {
        cout<<"\nBooking Not Found"<<endl;
    }
}

//====================================================
// COMB SORT ROOM PRICE
//====================================================

void ReservationManager::combSortRooms()
{
    loadRooms();

    int gap = roomCount;
    bool swapped = true;

    while(gap != 1 || swapped)
    {
        gap = (gap * 10) / 13;

        if(gap < 1)
            gap = 1;

        swapped = false;

        for(int i=0;i+gap<roomCount;i++)
        {
            if(room[i].roomPrice >
               room[i+gap].roomPrice)
            {
                Room temp;

                temp = room[i];
                room[i] = room[i+gap];
                room[i+gap] = temp;

                swapped = true;
            }
        }
    }

    cout<<"\n===== ROOMS SORTED BY PRICE ====="<<endl;

    cout<<left
        <<setw(10)<<"ID"
        <<setw(15)<<"TYPE"
        <<setw(10)<<"PRICE"
        <<endl;

    for(int i=0;i<roomCount;i++)
    {
        cout<<left
            <<setw(10)<<room[i].roomID
            <<setw(15)<<room[i].roomType
            <<setw(10)<<room[i].roomPrice
            <<endl;
    }
}

//====================================================
// HEAPIFY
//====================================================

void ReservationManager::heapify(
    Reservation arr[],
    int n,
    int i)
{
    int largest = i;

    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if(left < n &&
       arr[left].bookingID >
       arr[largest].bookingID)
    {
        largest = left;
    }

    if(right < n &&
       arr[right].bookingID >
       arr[largest].bookingID)
    {
        largest = right;
    }

    if(largest != i)
    {
        Reservation temp;

        temp = arr[i];
        arr[i] = arr[largest];
        arr[largest] = temp;

        heapify(arr,n,largest);
    }
}

//====================================================
// HEAP SORT
//====================================================

void ReservationManager::heapSortReservations()
{
    if(head == NULL)
    {
        cout<<"\nNo Reservation Found"<<endl;
        return;
    }

    Reservation arr[100];
    int count = 0;

    ReservationNode* temp = head;

    while(temp != NULL)
    {
        arr[count] = temp->data;
        count++;
        temp = temp->next;
    }

    for(int i=count/2-1;i>=0;i--)
    {
        heapify(arr,count,i);
    }

    for(int i=count-1;i>0;i--)
    {
        Reservation swapTemp;

        swapTemp = arr[0];
        arr[0] = arr[i];
        arr[i] = swapTemp;

        heapify(arr,i,0);
    }

    cout<<"\n===== HEAP SORT RESULT ====="<<endl;

    for(int i=0;i<count;i++)
    {
        cout<<"Booking ID : "
            <<arr[i].bookingID<<endl;

        cout<<"Customer ID : "
            <<arr[i].customerID<<endl;

        cout<<"Room ID : "
            <<arr[i].roomID<<endl;

        cout<<"--------------------"<<endl;
    }
}

//====================================================
// GENERATE REPORT
//====================================================

void ReservationManager::generateReport()
{
    if(head == NULL)
    {
        cout<<"\nNo Reservation Data"<<endl;
        return;
    }

    int totalReservation = 0;

    double totalRevenue = 0;

    int highestBookingID = 0;

    ReservationNode* temp = head;

    while(temp != NULL)
    {
        totalReservation++;

        totalRevenue += temp->data.totalPrice;

        if(temp->data.bookingID > highestBookingID)
        {
            highestBookingID =
                temp->data.bookingID;
        }

        temp = temp->next;
    }

    double averageRevenue =
        totalRevenue / totalReservation;

    ofstream report("Report.txt");

    report<<"===== HOTEL REPORT ====="<<endl;
    report<<endl;

    report<<"Total Reservations : "
          <<totalReservation<<endl;

    report<<"Total Revenue : RM"
          <<totalRevenue<<endl;

    report<<"Average Revenue : RM"
          <<averageRevenue<<endl;

    report<<"Highest Booking ID : "
          <<highestBookingID<<endl;

    report.close();

    cout<<"\n===== HOTEL REPORT ====="<<endl;

    cout<<"Total Reservations : "
        <<totalReservation<<endl;

    cout<<"Total Revenue : RM"
        <<totalRevenue<<endl;

    cout<<"Average Revenue : RM"
        <<averageRevenue<<endl;

    cout<<"Highest Booking ID : "
        <<highestBookingID<<endl;

    cout<<"\nReport Saved To Report.txt"<<endl;
}

ReservationManager::~ReservationManager()
{
    ReservationNode* temp;

    while(head != NULL)
    {
        temp = head;
        head = head->next;
        delete temp;
    }
}

//====================================================
// DASHBOARD
//====================================================

void ReservationManager::dashboard()
{
    loadRooms();

    int totalRooms = roomCount;

    int totalReservations = 0;

    double totalRevenue = 0;

    ReservationNode* temp = head;

    while(temp != NULL)
    {
        totalReservations++;

        totalRevenue += temp->data.totalPrice;

        temp = temp->next;
    }

    cout<<"\n===== ADMIN DASHBOARD ====="<<endl;

    cout<<"Total Rooms        : "
        <<totalRooms<<endl;

    cout<<"Total Reservations : "
        <<totalReservations<<endl;

    cout<<"Total Revenue      : RM"
        <<totalRevenue<<endl;
}

void ReservationManager::receiptHistory()
{
    ifstream file("Receipt.txt");

    string line;

    cout<<"\n===== RECEIPT HISTORY ====="
        <<endl;

    while(getline(file,line))
    {
        cout<<line<<endl;
    }

    file.close();
}

void ReservationManager::monthlyRevenue()
{
    if(head == NULL)
    {
        cout<<"\nNo Data"<<endl;
        return;
    }

    double revenue = 0;

    ReservationNode* temp = head;

    while(temp != NULL)
    {
        revenue += temp->data.totalPrice;

        temp = temp->next;
    }

    cout<<"\n===== MONTHLY REVENUE ====="
        <<endl;

    cout<<"Total Revenue : RM"
        <<revenue
        <<endl;
}

void ReservationManager::reservationStatistics()
{
    if(head == NULL)
    {
        cout<<"\nNo Reservation Data Found"<<endl;
        return;
    }

    int count = 0;

    double highest = 0;

    double lowest = head->data.totalPrice;

    ReservationNode* temp = head;

    while(temp != NULL)
    {
        count++;

        if(temp->data.totalPrice > highest)
        {
            highest = temp->data.totalPrice;
        }

        if(temp->data.totalPrice < lowest)
        {
            lowest = temp->data.totalPrice;
        }

        temp = temp->next;
    }

    cout<<"\n===== RESERVATION STATISTICS ====="<<endl;

    cout<<"Total Reservation : "
        <<count
        <<endl;

    cout<<"Highest Payment : RM"
        <<highest
        <<endl;

    cout<<"Lowest Payment : RM"
        <<lowest
        <<endl;
}

void ReservationManager::highestBooking()
{
    if(head == NULL)
        return;

    ReservationNode* temp = head;

    Reservation highest =
        temp->data;

    while(temp != NULL)
    {
        if(temp->data.totalPrice >
           highest.totalPrice)
        {
            highest =
                temp->data;
        }

        temp = temp->next;
    }

    cout<<"\n===== HIGHEST BOOKING ====="
        <<endl;

    cout<<"Booking ID : "
        <<highest.bookingID
        <<endl;

    cout<<"Amount : RM"
        <<highest.totalPrice
        <<endl;
}

void ReservationManager::lowestBooking()
{
    if(head == NULL)
        return;

    ReservationNode* temp = head;

    Reservation lowest =
        temp->data;

    while(temp != NULL)
    {
        if(temp->data.totalPrice <
           lowest.totalPrice)
        {
            lowest =
                temp->data;
        }

        temp = temp->next;
    }

    cout<<"\n===== LOWEST BOOKING ====="
        <<endl;

    cout<<"Booking ID : "
        <<lowest.bookingID
        <<endl;

    cout<<"Amount : RM"
        <<lowest.totalPrice
        <<endl;
}

void ReservationManager::customerFeedback()
{
    string name;
    string feedback;

    cout<<"\n===== CUSTOMER FEEDBACK ====="
        <<endl;

    cout<<"Customer Name : ";

    cin>>name;

    cin.ignore();

    cout<<"Feedback : ";

    getline(cin,feedback);

    ofstream file(
        "Feedback.txt",
        ios::app
    );

    file<<name<<" : "
        <<feedback
        <<endl;

    file.close();

    cout<<"\nFeedback Saved"
        <<endl;
}

void ReservationManager::aboutSystem()
{
    cout<<"\n===== ABOUT SYSTEM ====="
        <<endl;

    cout<<"Hotel Reservation "
        <<"Management System"
        <<endl;

    cout<<"Version : 1.0"
        <<endl;

    cout<<"Developed Using C++"
        <<endl;

    cout<<"Data Structure : "
        <<"Linked List"
        <<endl;

    cout<<"Searching : "
        <<"Binary Search"
        <<endl;

    cout<<"Sorting : "
        <<"Comb Sort and "
        <<"Heap Sort"
        <<endl;

    cout<<"File Handling : "
        <<"TXT File Storage"
        <<endl;

    cout<<"Developer : "
        <<"Group Project"
        <<endl;
}

//====================================================
// PRINT RECEIPT
//====================================================

void ReservationManager::printBookingReceipt()
{
    int bookingID;

    cout<<"\nEnter Booking ID : ";
    cin>>bookingID;

    ReservationNode* temp = head;

    while(temp != NULL)
    {
        if(temp->data.bookingID == bookingID)
        {
            ofstream receipt(
                "Receipt.txt");

            receipt<<"===== RECEIPT ====="
                   <<endl;

            receipt<<"Booking ID : "
                   <<temp->data.bookingID
                   <<endl;

            receipt<<"Customer ID : "
                   <<temp->data.customerID
                   <<endl;

            receipt<<"Room ID : "
                   <<temp->data.roomID
                   <<endl;

            receipt<<"Total Payment : RM"
                   <<temp->data.totalPrice
                   <<endl;

            receipt.close();

            cout<<"\n===== RECEIPT ====="
                <<endl;

            cout<<"Booking ID : "
                <<temp->data.bookingID
                <<endl;

            cout<<"Customer ID : "
                <<temp->data.customerID
                <<endl;

            cout<<"Room ID : "
                <<temp->data.roomID
                <<endl;

            cout<<"Total Payment : RM"
                <<temp->data.totalPrice
                <<endl;

            cout<<"\nReceipt Saved To Receipt.txt"
                <<endl;

            return;
        }

        temp = temp->next;
    }

    cout<<"\nBooking Not Found"<<endl;
}


//====================================================
// ROOM MANAGEMENT FUNCTIONS
//====================================================

void RoomManagement::loadRooms()
{
    ifstream file("Room.txt");

    roomCount = 0;

    while(file >> room[roomCount].roomID
               >> room[roomCount].roomType
               >> room[roomCount].roomPrice
               >> room[roomCount].available)
    {
        roomCount++;
    }

    file.close();
}

void RoomManagement::displayRooms()
{
    loadRooms();

    cout<<"\n===== ROOM LIST ====="<<endl;

    cout<<left
        <<setw(10)<<"ID"
        <<setw(15)<<"TYPE"
        <<setw(10)<<"PRICE"
        <<setw(10)<<"STATUS"
        <<endl;

    for(int i=0;i<roomCount;i++)
    {
        cout<<left
            <<setw(10)<<room[i].roomID
            <<setw(15)<<room[i].roomType
            <<setw(10)<<room[i].roomPrice;

        if(room[i].available)
            cout<<"Available";
        else
            cout<<"Occupied";

        cout<<endl;
    }
}

void RoomManagement::addRoom()
{
    Room r;

    cout<<"\n===== ADD ROOM ====="<<endl;

    cout<<"Room ID : ";
    cin>>r.roomID;

    cout<<"Room Type : ";
    cin>>r.roomType;

    cout<<"Room Price : ";
    cin>>r.roomPrice;
    
    try
{
    if(r.roomPrice <= 0)
    {
        throw r.roomPrice;
    }
}
catch(...)
{
    cout<<"\nInvalid Room Price"
        <<endl;

    return;
}

    r.available = true;

    ofstream file("Room.txt",ios::app);

    file<<r.roomID<<" "
        <<r.roomType<<" "
        <<r.roomPrice<<" "
        <<r.available
        <<endl;

    file.close();

    cout<<"\nRoom Added Successfully"<<endl;
}

//====================================================
// EDIT ROOM
//====================================================

void RoomManagement::editRoom()
{
    loadRooms();

    int id;

    cout<<"\nEnter Room ID To Edit : ";
    cin>>id;

    bool found = false;

    for(int i=0;i<roomCount;i++)
    {
        if(room[i].roomID == id)
        {
            found = true;

            cout<<"\nNew Room Type : ";
            cin>>room[i].roomType;

            cout<<"New Room Price : ";
            cin>>room[i].roomPrice;

            break;
        }
    }

    if(!found)
    {
        cout<<"\nRoom Not Found"<<endl;
        return;
    }

    ofstream file("Room.txt");

    for(int i=0;i<roomCount;i++)
    {
        file<<room[i].roomID<<" "
            <<room[i].roomType<<" "
            <<room[i].roomPrice<<" "
            <<room[i].available
            <<endl;
    }

    file.close();

    cout<<"\nRoom Updated Successfully"<<endl;
}

//====================================================
// DELETE ROOM
//====================================================

void RoomManagement::deleteRoom()
{
    loadRooms();

    int id;

    cout<<"\nEnter Room ID To Delete : ";
    cin>>id;

    bool found = false;

    ofstream file("temp.txt");

    for(int i=0;i<roomCount;i++)
    {
        if(room[i].roomID == id)
        {
            found = true;
            continue;
        }

        file<<room[i].roomID<<" "
            <<room[i].roomType<<" "
            <<room[i].roomPrice<<" "
            <<room[i].available
            <<endl;
    }

    file.close();

    remove("Room.txt");
    rename("temp.txt","Room.txt");

    if(found)
        cout<<"\nRoom Deleted Successfully"<<endl;
    else
        cout<<"\nRoom Not Found"<<endl;
}

void RoomManagement::searchRoomType()
{
    loadRooms();

    char type[30];

    cout<<"\nEnter Room Type : ";

    cin>>type;

    for(int i=0;i<roomCount;i++)
    {
        if(strcmp(room[i].roomType,type)==0)
        {
            cout<<"\nRoom ID : "
                <<room[i].roomID
                <<endl;

            cout<<"Price : RM"
                <<room[i].roomPrice
                <<endl;
        }
    }
}

void RoomManagement::searchRoomPrice()
{
    loadRooms();

    double maxPrice;

    cout<<"\nMaximum Price : ";

    cin>>maxPrice;

    for(int i=0;i<roomCount;i++)
    {
        if(room[i].roomPrice <= maxPrice)
        {
            cout<<"\nRoom ID : "
                <<room[i].roomID
                <<endl;

            cout<<"Type : "
                <<room[i].roomType
                <<endl;
        }
    }
}

void RoomManagement::availableRooms()
{
    loadRooms();

    cout<<"\n===== AVAILABLE ROOMS ====="
        <<endl;

    for(int i=0;i<roomCount;i++)
    {
        if(room[i].available)
        {
            cout<<"Room ID : "
                <<room[i].roomID
                <<endl;

            cout<<"Type : "
                <<room[i].roomType
                <<endl;
        }
    }
}
//====================================================
// FRIEND FUNCTIONS
//====================================================

void displayRoomInfo(Room& r)
{
    cout<<"\n===== ROOM INFO ====="<<endl;

    cout<<"Room ID : "
        <<r.roomID<<endl;

    cout<<"Type : "
        <<r.roomType<<endl;

    cout<<"Price : RM"
        <<r.roomPrice<<endl;
}

void displayReservationInfo(Reservation& r)
{
    cout<<"\n===== RESERVATION INFO ====="<<endl;

    cout<<"Booking ID : "
        <<r.bookingID<<endl;

    cout<<"Customer ID : "
        <<r.customerID<<endl;

    cout<<"Room ID : "
        <<r.roomID<<endl;
}

void printReceipt(Reservation& r)
{
    cout<<"\n===== RECEIPT ====="<<endl;

    cout<<"Booking ID : "
        <<r.bookingID<<endl;

    cout<<"Total Payment : RM"
        <<r.totalPrice<<endl;
}

void generateSummary(Admin& a)
{
    cout<<"\n===== ADMIN SUMMARY ====="<<endl;
}

int main()
{
    ReservationManager rm;
    Customer customer;
    Admin admin;
    WaitingQueue queue;
    CancelStack stack;
    
    int choice;

    do
    {
        cout<<"\n===== HOTEL RESERVATION SYSTEM ====="<<endl;
        cout<<"1. Customer Registration"<<endl;
        cout<<"2. Customer Login"<<endl;
        cout<<"3. Add Reservation"<<endl;
        cout<<"4. Display Reservation"<<endl;
        cout<<"5. Delete Reservation"<<endl;
        cout<<"6. Search Reservation"<<endl;
        cout<<"7. Display Rooms"<<endl;
        cout<<"8. Add Room"<<endl;
        cout<<"9. Edit Room"<<endl;
        cout<<"10. Delete Room"<<endl;
        cout<<"11. Binary Search Booking"<<endl;
        cout<<"12. Sort Room By Price"<<endl;
        cout<<"13. Heap Sort Reservation"<<endl;
        cout<<"14. Generate Report"<<endl;
        cout<<"15. Admin Dashboard"<<endl;
        cout<<"16. Print Receipt"<<endl;
        cout<<"17. Add Waiting List"<<endl;
        cout<<"18. Serve Waiting List"<<endl;
        cout<<"19. Display Waiting List"<<endl;
        cout<<"20. View Cancel History"<<endl;
        cout<<"21. View Customer Profile"<<endl;
        cout<<"22. Update Customer Profile"<<endl;
        cout<<"23. Change Password"<<endl;
        cout<<"24. Delete Customer Account"<<endl;
        cout<<"25. Update Reservation"<<endl;
        cout<<"26. Search By Customer ID"<<endl;
        cout<<"27. Booking History"<<endl;
        cout<<"28. Search Room Type"<<endl;
        cout<<"29. Search Room Price"<<endl;
        cout<<"30. Available Rooms"<<endl;
        cout<<"31. Receipt History"<<endl;
        cout<<"32. Monthly Revenue"<<endl;
        cout<<"33. Reservation Statistics"<<endl;
        cout<<"34. Highest Booking"<<endl;
        cout<<"35. Lowest Booking"<<endl;
        cout<<"36. View Admin Profile"<<endl;
        cout<<"37. Change Admin Password"<<endl;
        cout<<"38. View All Customers"<<endl;
        cout<<"39. Search Customer"<<endl;
        cout<<"40. Delete Customer"<<endl;
        cout<<"41. Customer Feedback"<<endl;
        cout<<"42. About System"<<endl;
        cout<<"0. Exit"<<endl;

        cout<<"Choice : ";
        cin>>choice;

        switch(choice)
        {
        	case 1:
                customer.registerCustomer();
                break;

            case 2:
                customer.login();
                break;
                
            case 3:
                rm.addReservation();
                break;

            case 4:
                rm.displayReservation();
                break;

            case 5:
                rm.deleteReservation();
                break;

            case 6:
                rm.searchReservation();
                break;
                
            case 7:
                rm.displayRooms();
                break;

            case 8:
                rm.addRoom();
                break;
                
            case 9:
                rm.editRoom();
                break;

            case 10:
                rm.deleteRoom();
                break;
            
            case 11:
                rm.binarySearchReservation();
                break;
                
            case 12:
                rm.combSortRooms();
                break;
                
            case 13:
                rm.heapSortReservations();
                break;
                
            case 14:
                rm.generateReport();
                break;
                
            case 15:
                rm.dashboard();
                break;
                
            case 16:
                rm.printBookingReceipt();
                break;
            
            case 17:
                queue.enqueue();
                break;

            case 18:
                queue.dequeue();
                break;

            case 19:
                queue.displayQueue();
                break;

            case 20:
                stack.display();
                break;
            
            case 21:
                customer.display();
                break;

            case 22:
                customer.updateProfile();
                break;

            case 23:
                customer.changePassword();
                break;

            case 24:
                customer.deleteAccount();
                break;
                
            case 25:
                rm.updateReservation();
                break;

            case 26:
                rm.searchByCustomerID();
                break;

            case 27:
                rm.bookingHistory();
                break;
                
            case 28:
                rm.searchRoomType();
                break;

            case 29:
                rm.searchRoomPrice();
                 break;

            case 30:
                rm.availableRooms();
                break;
            
            case 31:
                rm.receiptHistory();
                break;
                
            case 32:
                rm.monthlyRevenue();
                break;

            case 33:
                rm.reservationStatistics();
                break;

            case 34:
                rm.highestBooking();
                break;

            case 35:
                rm.lowestBooking();
                break;
                
            case 36:
                admin.viewProfile();
                break;

            case 37:
                admin.changePassword();
                break;

            case 38:
                admin.viewAllCustomers();
                break;

            case 39:
                admin.searchCustomer();
                break;

            case 40:
                admin.deleteCustomer();
                break;
                
            case 41:
                rm.customerFeedback();
                break;

            case 42:
                rm.aboutSystem();
                break;
        }

    }while(choice != 0);

    return 0;
}
