#ifndef INVESTIGATOR_H
#define INVESTIGATOR_H

#include <string>
#include <iostream>

/*
 * Investigator
 * ------------
 * Independent entity in the ER model. Demonstrates encapsulation,
 * overloaded constructors, a friend function, and operator overloading
 * that is independent of the Evidence class hierarchy.
 */
class Investigator {
private:
    int investigatorId;
    std::string badgeNumber;
    std::string firstName;
    std::string lastName;
    std::string department;
    std::string email;
    std::string phone;

public:
    Investigator();
    Investigator(int investigatorId, const std::string& badgeNumber,
                 const std::string& firstName, const std::string& lastName,
                 const std::string& department, const std::string& email,
                 const std::string& phone);
    ~Investigator();

    // Getters
    int getInvestigatorId() const;
    std::string getBadgeNumber() const;
    std::string getFirstName() const;
    std::string getLastName() const;
    std::string getFullName() const;
    std::string getDepartment() const;
    std::string getEmail() const;
    std::string getPhone() const;

    // Setters
    void setInvestigatorId(int id);
    void setDepartment(const std::string& department);
    void setEmail(const std::string& email);
    void setPhone(const std::string& phone);

    // Friend function: needs to print an audit line combining private
    // fields from Investigator without exposing every field publicly.
    friend void printAuditLine(const Investigator& inv, const std::string& action);

    // Operator overloading: two investigators are "equal" if their
    // badge numbers (candidate key) match.
    friend bool operator==(const Investigator& lhs, const Investigator& rhs);
    friend std::ostream& operator<<(std::ostream& out, const Investigator& inv);
};

#endif // INVESTIGATOR_H
