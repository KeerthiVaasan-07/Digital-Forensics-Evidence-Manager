#ifndef EVIDENCE_H
#define EVIDENCE_H

#include <string>
#include <iostream>

/*
 * Evidence
 * --------
 * Abstract base class for the EER "supertype" Evidence entity.
 * DigitalEvidence and PhysicalEvidence (subtypes / specializations)
 * inherit from this class.
 *
 * C++ concepts demonstrated in this class:
 *   - Encapsulation      : all data members are private
 *   - Constructors        : default + parameterized (function overloading)
 *   - Destructor          : virtual, so derived destructors run correctly
 *   - Getter / Setter     : accessors/mutators for every private member
 *   - Dynamic function    : pure virtual displayDetails()/getCategory()
 *                           resolved at runtime (dynamic polymorphism)
 *   - Friend function     : operator== and operator<< need access to
 *                           private hash_value/evidenceTag without
 *                           exposing them publicly beyond controlled getters
 *   - Operator overloading: operator==, operator<<, operator<
 */
class Evidence {
private:
    int evidenceId;
    int caseId;
    std::string evidenceTag;     // unique label / barcode
    std::string description;
    std::string dateCollected;
    int collectedBy;             // investigator_id (FK)
    std::string storageLocation;
    std::string hashValue;       // SHA-256 style integrity hash
    std::string status;

public:
    // ---- Constructors (overloaded) ----
    Evidence();                                    // default constructor
    Evidence(int evidenceId, int caseId, const std::string& evidenceTag,
             const std::string& description, const std::string& dateCollected,
             int collectedBy, const std::string& storageLocation,
             const std::string& hashValue, const std::string& status);

    // ---- Destructor (virtual for correct polymorphic cleanup) ----
    virtual ~Evidence();

    // ---- Getters ----
    int getEvidenceId() const;
    int getCaseId() const;
    std::string getEvidenceTag() const;
    std::string getDescription() const;
    std::string getDateCollected() const;
    int getCollectedBy() const;
    std::string getStorageLocation() const;
    std::string getHashValue() const;
    std::string getStatus() const;

    // ---- Setters ----
    void setEvidenceId(int id);
    void setDescription(const std::string& description);
    void setStorageLocation(const std::string& storageLocation);
    void setHashValue(const std::string& hashValue);
    void setStatus(const std::string& status);

    // ---- Dynamic (virtual) functions: overridden by subtypes ----
    virtual void displayDetails() const;
    virtual std::string getCategory() const;

    // ---- Friend functions / overloaded operators ----
    // Compares two pieces of evidence by their integrity hash. Declared
    // friend because it directly inspects hashValue of BOTH operands
    // rather than going through a public getter chain.
    friend bool operator==(const Evidence& lhs, const Evidence& rhs);

    // Streams a human-readable summary of the evidence to an ostream.
    friend std::ostream& operator<<(std::ostream& out, const Evidence& e);

    // Orders evidence by collection date (used when sorting evidence lists)
    bool operator<(const Evidence& other) const;
};

#endif // EVIDENCE_H
