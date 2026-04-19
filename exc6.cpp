#include <iostream>
#include <vector>
#include <string>

using namespace std;

// מחלקת בסיס מופשטת
class Employee {
protected:
    string name;
public:
    Employee(string n) : name(n) {}

    // פונקציה וירטואלית טהורה - מחייבת מימוש במחלקות הבנות
    virtual void calculateSalary() = 0;

    virtual void display() {
        cout << "Employee: " << name;
    }

    // destructor וירטואלי חשוב מאוד כשעובדים עם ירושה!
    virtual ~Employee() {}
};

// מחלקה לעובד בשכר גלובלי
class FullTimeEmployee : public Employee {
private:
    double monthlySalary;
public:
    FullTimeEmployee(string n, double salary) : Employee(n), monthlySalary(salary) {}

    void calculateSalary() override {
        cout << "Fixed Salary: " << monthlySalary << " NIS";
    }
};

// מחלקה לעובד לפי שעה
class HourlyEmployee : public Employee {
private:
    double hourlyRate;
    int hoursWorked;
public:
    HourlyEmployee(string n, double rate, int hours)
        : Employee(n), hourlyRate(rate), hoursWorked(hours) {}

    void calculateSalary() override {
        cout << "Hourly Salary: " << (hourlyRate * hoursWorked) << " NIS";
    }
};

int main() {
    // יצירת וקטור של מצביעים למחלקת הבסיס
    vector<Employee*> staff;

    staff.push_back(new FullTimeEmployee("Yossi", 12000));
    staff.push_back(new HourlyEmployee("Sara", 50, 160));

    // כאן קורה הקסם של Virtual Functions
    for (Employee* emp : staff) {
        emp->display();
        cout << " -> ";
        emp->calculateSalary(); // יקרא לפונקציה הנכונה בזמן ריצה
        cout << endl;
    }

    // שחרור זיכרון
    for (Employee* emp : staff) {
        delete emp;
    }

    return 0;
}