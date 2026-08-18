#ifndef CASE_H
#define CASE_H

#include <string>
#include <iostream>

/*
 * Case
 * ----
 * Represents the Cases entity. A case owns many Evidence records
 * (1-to-many relationship reduced from the ER diagram).
 */
class Case {
private:
    int caseId;
    std::string caseNumber;
    std::string title;
    std::string description;
    std::string dateOpened;
    std::string dateClosed;
    std::string status;
    int leadInvestigatorId;

public:
    Case();
    Case(int caseId, const std::string& caseNumber, const std::string& title,
         const std::string& description, const std::string& dateOpened,
         const std::string& dateClosed, const std::string& status,
         int leadInvestigatorId);
    ~Case();

    // Getters
    int getCaseId() const;
    std::string getCaseNumber() const;
    std::string getTitle() const;
    std::string getDescription() const;
    std::string getDateOpened() const;
    std::string getDateClosed() const;
    std::string getStatus() const;
    int getLeadInvestigatorId() const;

    // Setters
    void setCaseId(int id);
    void setStatus(const std::string& status);
    void setDateClosed(const std::string& date);

    // Friend function: prints a formatted case summary using private
    // fields directly (demonstrates friend access without getters).
    friend void printCaseSummary(const Case& c);

    friend std::ostream& operator<<(std::ostream& out, const Case& c);
};

#endif // CASE_H
