#include "Evidence.h"
#include <iomanip>

// ---- Constructors ----
Evidence::Evidence()
    : evidenceId(0), caseId(0), evidenceTag("UNASSIGNED"), description(""),
      dateCollected(""), collectedBy(0), storageLocation(""), hashValue(""),
      status("Collected") {
}

Evidence::Evidence(int evidenceId, int caseId, const std::string& evidenceTag,
                    const std::string& description, const std::string& dateCollected,
                    int collectedBy, const std::string& storageLocation,
                    const std::string& hashValue, const std::string& status)
    : evidenceId(evidenceId), caseId(caseId), evidenceTag(evidenceTag),
      description(description), dateCollected(dateCollected), collectedBy(collectedBy),
      storageLocation(storageLocation), hashValue(hashValue), status(status) {
}

// ---- Destructor ----
Evidence::~Evidence() {
    // Nothing to release manually here; virtual destructor ensures
    // DigitalEvidence::~DigitalEvidence() / PhysicalEvidence::~PhysicalEvidence()
    // run first when deleting through a base-class pointer.
}

// ---- Getters (encapsulation: controlled read access) ----
int Evidence::getEvidenceId() const { return evidenceId; }
int Evidence::getCaseId() const { return caseId; }
std::string Evidence::getEvidenceTag() const { return evidenceTag; }
std::string Evidence::getDescription() const { return description; }
std::string Evidence::getDateCollected() const { return dateCollected; }
int Evidence::getCollectedBy() const { return collectedBy; }
std::string Evidence::getStorageLocation() const { return storageLocation; }
std::string Evidence::getHashValue() const { return hashValue; }
std::string Evidence::getStatus() const { return status; }

// ---- Setters (encapsulation: controlled write access) ----
void Evidence::setEvidenceId(int id) { evidenceId = id; }
void Evidence::setDescription(const std::string& d) { description = d; }
void Evidence::setStorageLocation(const std::string& loc) { storageLocation = loc; }
void Evidence::setHashValue(const std::string& h) { hashValue = h; }
void Evidence::setStatus(const std::string& s) { status = s; }

// ---- Dynamic (virtual) functions ----
void Evidence::displayDetails() const {
    std::cout << "[Evidence #" << evidenceId << "] Tag: " << evidenceTag
              << " | " << description << " | Status: " << status << "\n";
}

std::string Evidence::getCategory() const {
    return "Generic";
}

// ---- Friend function implementations ----
bool operator==(const Evidence& lhs, const Evidence& rhs) {
    // Two evidence records are considered "matching" (unaltered copies)
    // if their integrity hashes are identical.
    return lhs.hashValue == rhs.hashValue && !lhs.hashValue.empty();
}

std::ostream& operator<<(std::ostream& out, const Evidence& e) {
    out << std::left << std::setw(6) << e.evidenceId
        << std::setw(14) << e.evidenceTag
        << std::setw(30) << e.description
        << std::setw(12) << e.status
        << std::setw(12) << e.dateCollected;
    return out;
}

// ---- Overloaded relational operator ----
bool Evidence::operator<(const Evidence& other) const {
    return dateCollected < other.dateCollected;
}
