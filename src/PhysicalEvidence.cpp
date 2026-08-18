#include "PhysicalEvidence.h"
#include <iomanip>

PhysicalEvidence::PhysicalEvidence()
    : Evidence(), weightGrams(0.0), dimensions(""), conditionNotes(""), containerType("") {
}

PhysicalEvidence::PhysicalEvidence(int evidenceId, int caseId, const std::string& evidenceTag,
                                    const std::string& description, const std::string& dateCollected,
                                    int collectedBy, const std::string& storageLocation,
                                    const std::string& hashValue, const std::string& status,
                                    double weightGrams, const std::string& dimensions,
                                    const std::string& conditionNotes, const std::string& containerType)
    : Evidence(evidenceId, caseId, evidenceTag, description, dateCollected, collectedBy,
               storageLocation, hashValue, status),
      weightGrams(weightGrams), dimensions(dimensions), conditionNotes(conditionNotes),
      containerType(containerType) {
}

PhysicalEvidence::~PhysicalEvidence() {
}

double PhysicalEvidence::getWeightGrams() const { return weightGrams; }
std::string PhysicalEvidence::getDimensions() const { return dimensions; }
std::string PhysicalEvidence::getConditionNotes() const { return conditionNotes; }
std::string PhysicalEvidence::getContainerType() const { return containerType; }

void PhysicalEvidence::setConditionNotes(const std::string& notes) { conditionNotes = notes; }
void PhysicalEvidence::setContainerType(const std::string& type) { containerType = type; }

void PhysicalEvidence::displayDetails() const {
    std::cout << "[Physical Evidence #" << getEvidenceId() << "] Tag: " << getEvidenceTag() << "\n"
              << "  Weight     : " << std::fixed << std::setprecision(1) << weightGrams << " g\n"
              << "  Dimensions : " << dimensions << "\n"
              << "  Container  : " << containerType << "\n"
              << "  Condition  : " << conditionNotes << "\n"
              << "  Status     : " << getStatus() << "\n";
}

std::string PhysicalEvidence::getCategory() const {
    return "Physical";
}

bool PhysicalEvidence::operator<(const PhysicalEvidence& other) const {
    return weightGrams < other.weightGrams;
}
