
#include <iostream>
#include <vector>
#include <memory>
#include <string>
using namespace std;

// Observer interface
class Observer
{
public:
    virtual void notify(const string& message) = 0;
    virtual ~Observer() {}
};

// Email notification observer
class EmailNotification : public Observer
{
private:
    string email;

public:
    EmailNotification(string e)
    {
        email = e;
    }

    void notify(const string& message) override
    {
        cout << "Email sent to " << email
             << ": " << message << endl;
    }
};

// SMS notification observer
class SMSNotification : public Observer
{
private:
    string phoneNumber;

public:
    SMSNotification(string number)
    {
        phoneNumber = number;
    }

    void notify(const string& message) override
    {
        cout << "SMS sent to " << phoneNumber
             << ": " << message << endl;
    }
};

// Factory class
class NotificationFactory
{
public:
    static shared_ptr<Observer> createNotification(
        const string& type,
        const string& receiver)
    {
        if (type == "EMAIL")
        {
            return make_shared<EmailNotification>(receiver);
        }
        else if (type == "SMS")
        {
            return make_shared<SMSNotification>(receiver);
        }

        return nullptr;
    }
};

// Singleton Event Manager
class EventManager
{
private:
    vector<shared_ptr<Observer>> observers;

    EventManager()
    {
    }

public:
    EventManager(const EventManager&) = delete;
    EventManager& operator=(const EventManager&) = delete;

    static EventManager& getInstance()
    {
        static EventManager instance;
        return instance;
    }

    void subscribe(shared_ptr<Observer> observer)
    {
        observers.push_back(observer);
    }

    void triggerEvent(const string& message)
    {
        cout << "\nEvent Triggered: "
             << message << endl;

        cout << "\nSending Notifications...\n";

        for (auto observer : observers)
        {
            observer->notify(message);
        }
    }
};

int main()
{
    EventManager& manager = EventManager::getInstance();

    int n;
    string type, receiver, message;

    cout << "Enter number of notifications: ";
    cin >> n;

    cin.ignore();

    for (int i = 0; i < n; i++)
    {
        cout << "\nEnter notification type (EMAIL/SMS): ";
        getline(cin, type);

        cout << "Enter Email ID or Phone Number: ";
        getline(cin, receiver);

        shared_ptr<Observer> user =
            NotificationFactory::createNotification(type, receiver);

        if (user != nullptr)
        {
            manager.subscribe(user);
            cout << "Notification subscribed successfully!" << endl;
        }
        else
        {
            cout << "Invalid notification type!" << endl;
        }
    }

    cout << "\nEnter Event Message: ";
    getline(cin, message);

    manager.triggerEvent(message);

    return 0;
}
