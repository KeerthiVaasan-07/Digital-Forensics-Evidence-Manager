#include "DigitalEvidence.h"
#include <iomanip>

DigitalEvidence::DigitalEvidence()
    : Evidence(), fileName(""), fileType(""), fileSizeKb(0.0),
      hashAlgorithm("SHA-256"), sourceDevice("") {
}

DigitalEvidence::DigitalEvidence(int evidenceId, int caseId, const std::string& evidenceTag,
                                  const std::string& description, const std::string& dateCollected,
                                  int collectedBy, const std::string& storageLocation,
                                  const std::string& hashValue, const std::string& status,
                                  const std::string& fileName, const std::string& fileType,
                                  double fileSizeKb, const std::string& hashAlgorithm,
                                  const std::string& sourceDevice)
    : Evidence(evidenceId, caseId, evidenceTag, description, dateCollected, collectedBy,
               storageLocation, hashValue, status),
      fileName(fileName), fileType(fileType), fileSizeKb(fileSizeKb),
      hashAlgorithm(hashAlgorithm), sourceDevice(sourceDevice) {
}

DigitalEvidence::~DigitalEvidence() {
    // Base Evidence::~Evidence() runs automatically after this body.
}

std::string DigitalEvidence::getFileName() const { return fileName; }
std::string DigitalEvidence::getFileType() const { return fileType; }
double DigitalEvidence::getFileSizeKb() const { return fileSizeKb; }
std::string DigitalEvidence::getHashAlgorithm() const { return hashAlgorithm; }
std::string DigitalEvidence::getSourceDevice() const { return sourceDevice; }

void DigitalEvidence::setFileName(const std::string& f) { fileName = f; }
void DigitalEvidence::setFileSizeKb(double sizeKb) { fileSizeKb = sizeKb; }

void DigitalEvidence::displayDetails() const {
    std::cout << "[Digital Evidence #" << getEvidenceId() << "] Tag: " << getEvidenceTag() << "\n"
              << "  File       : " << fileName << " (" << fileType << ", "
              << std::fixed << std::setprecision(2) << fileSizeKb << " KB)\n"
              << "  Hash (" << hashAlgorithm << "): " << getHashValue() << "\n"
              << "  Source     : " << sourceDevice << "\n"
              << "  Status     : " << getStatus() << "\n";
}

std::string DigitalEvidence::getCategory() const {
    return "Digital";
}
