#include "Investigator.h"

Investigator::Investigator()
    : investigatorId(0), badgeNumber(""), firstName(""), lastName(""),
      department(""), email(""), phone("") {
}

Investigator::Investigator(int investigatorId, const std::string& badgeNumber,
                            const std::string& firstName, const std::string& lastName,
                            const std::string& department, const std::string& email,
                            const std::string& phone)
    : investigatorId(investigatorId), badgeNumber(badgeNumber), firstName(firstName),
      lastName(lastName), department(department), email(email), phone(phone) {
}

Investigator::~Investigator() {
}

int Investigator::getInvestigatorId() const { return investigatorId; }
std::string Investigator::getBadgeNumber() const { return badgeNumber; }
std::string Investigator::getFirstName() const { return firstName; }
std::string Investigator::getLastName() const { return lastName; }
std::string Investigator::getFullName() const { return firstName + " " + lastName; }
std::string Investigator::getDepartment() const { return department; }
std::string Investigator::getEmail() const { return email; }
std::string Investigator::getPhone() const { return phone; }

void Investigator::setInvestigatorId(int id) { investigatorId = id; }
void Investigator::setDepartment(const std::string& d) { department = d; }
void Investigator::setEmail(const std::string& e) { email = e; }
void Investigator::setPhone(const std::string& p) { phone = p; }

void printAuditLine(const Investigator& inv, const std::string& action) {
    // Friend function: accesses private members directly (no getters)
    std::cout << "[AUDIT] " << inv.firstName << " " << inv.lastName
              << " (Badge " << inv.badgeNumber << ") -> " << action << "\n";
}

bool operator==(const Investigator& lhs, const Investigator& rhs) {
    return lhs.badgeNumber == rhs.badgeNumber;
}

std::ostream& operator<<(std::ostream& out, const Investigator& inv) {
    out << inv.investigatorId << " | " << inv.getFullName() << " | "
        << inv.department << " | " << inv.badgeNumber;
    return out;
}
