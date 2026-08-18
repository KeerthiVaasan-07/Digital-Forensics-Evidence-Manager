#ifndef PHYSICAL_EVIDENCE_H
#define PHYSICAL_EVIDENCE_H

#include "Evidence.h"

/*
 * PhysicalEvidence : public Evidence
 * ------------------------------------
 * Second specialization of the Evidence supertype (EER disjoint
 * specialization: an evidence item is EITHER Digital OR Physical).
 */
class PhysicalEvidence : public Evidence {
private:
    double weightGrams;
    std::string dimensions;
    std::string conditionNotes;
    std::string containerType;

public:
    PhysicalEvidence();
    PhysicalEvidence(int evidenceId, int caseId, const std::string& evidenceTag,
                      const std::string& description, const std::string& dateCollected,
                      int collectedBy, const std::string& storageLocation,
                      const std::string& hashValue, const std::string& status,
                      double weightGrams, const std::string& dimensions,
                      const std::string& conditionNotes, const std::string& containerType);

    ~PhysicalEvidence() override;

    // Getters
    double getWeightGrams() const;
    std::string getDimensions() const;
    std::string getConditionNotes() const;
    std::string getContainerType() const;

    // Setters
    void setConditionNotes(const std::string& notes);
    void setContainerType(const std::string& type);

    // Overridden dynamic functions
    void displayDetails() const override;
    std::string getCategory() const override;

    // Extra overload of operator< scoped to PhysicalEvidence (compares by
    // weight instead of date) -- illustrates operator overloading again
    // with different semantics per class.
    bool operator<(const PhysicalEvidence& other) const;
};

#endif // PHYSICAL_EVIDENCE_H
