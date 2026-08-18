#include "Case.h"

Case::Case()
    : caseId(0), caseNumber(""), title(""), description(""), dateOpened(""),
      dateClosed(""), status("Open"), leadInvestigatorId(0) {
}

Case::Case(int caseId, const std::string& caseNumber, const std::string& title,
           const std::string& description, const std::string& dateOpened,
           const std::string& dateClosed, const std::string& status,
           int leadInvestigatorId)
    : caseId(caseId), caseNumber(caseNumber), title(title), description(description),
      dateOpened(dateOpened), dateClosed(dateClosed), status(status),
      leadInvestigatorId(leadInvestigatorId) {
}

Case::~Case() {
}

int Case::getCaseId() const { return caseId; }
std::string Case::getCaseNumber() const { return caseNumber; }
std::string Case::getTitle() const { return title; }
std::string Case::getDescription() const { return description; }
std::string Case::getDateOpened() const { return dateOpened; }
std::string Case::getDateClosed() const { return dateClosed; }
std::string Case::getStatus() const { return status; }
int Case::getLeadInvestigatorId() const { return leadInvestigatorId; }

void Case::setCaseId(int id) { caseId = id; }
void Case::setStatus(const std::string& s) { status = s; }
void Case::setDateClosed(const std::string& d) { dateClosed = d; }

void printCaseSummary(const Case& c) {
    std::cout << "Case " << c.caseNumber << " - " << c.title
              << " [" << c.status << "] opened " << c.dateOpened << "\n";
}

std::ostream& operator<<(std::ostream& out, const Case& c) {
    out << c.caseId << " | " << c.caseNumber << " | " << c.title << " | " << c.status;
    return out;
}
