#ifndef DIGITAL_EVIDENCE_H
#define DIGITAL_EVIDENCE_H

#include "Evidence.h"

/*
 * DigitalEvidence : public Evidence
 * ----------------------------------
 * Demonstrates INHERITANCE (single, public) from the Evidence base
 * class and overrides the base class's dynamic (virtual) functions
 * to provide category-specific behaviour -> runtime polymorphism.
 */
class DigitalEvidence : public Evidence {
private:
    std::string fileName;
    std::string fileType;
    double fileSizeKb;
    std::string hashAlgorithm;
    std::string sourceDevice;

public:
    DigitalEvidence();
    DigitalEvidence(int evidenceId, int caseId, const std::string& evidenceTag,
                     const std::string& description, const std::string& dateCollected,
                     int collectedBy, const std::string& storageLocation,
                     const std::string& hashValue, const std::string& status,
                     const std::string& fileName, const std::string& fileType,
                     double fileSizeKb, const std::string& hashAlgorithm,
                     const std::string& sourceDevice);

    ~DigitalEvidence() override; // destructor for the derived part

    // Getters
    std::string getFileName() const;
    std::string getFileType() const;
    double getFileSizeKb() const;
    std::string getHashAlgorithm() const;
    std::string getSourceDevice() const;

    // Setters
    void setFileName(const std::string& fileName);
    void setFileSizeKb(double sizeKb);

    // Overridden dynamic functions
    void displayDetails() const override;
    std::string getCategory() const override;
};

#endif // DIGITAL_EVIDENCE_H
