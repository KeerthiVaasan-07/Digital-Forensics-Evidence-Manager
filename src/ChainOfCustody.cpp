#include "ChainOfCustody.h"

ChainOfCustody::ChainOfCustody()
    : custodyId(0), evidenceId(0), investigatorId(0), action(""), actionDate(""),
      fromLocation(""), toLocation(""), notes("") {
}

ChainOfCustody::ChainOfCustody(int custodyId, int evidenceId, int investigatorId,
                                const std::string& action, const std::string& actionDate,
                                const std::string& fromLocation, const std::string& toLocation,
                                const std::string& notes)
    : custodyId(custodyId), evidenceId(evidenceId), investigatorId(investigatorId),
      action(action), actionDate(actionDate), fromLocation(fromLocation),
      toLocation(toLocation), notes(notes) {
}

ChainOfCustody::~ChainOfCustody() {
}

int ChainOfCustody::getCustodyId() const { return custodyId; }
int ChainOfCustody::getEvidenceId() const { return evidenceId; }
int ChainOfCustody::getInvestigatorId() const { return investigatorId; }
std::string ChainOfCustody::getAction() const { return action; }
std::string ChainOfCustody::getActionDate() const { return actionDate; }
std::string ChainOfCustody::getFromLocation() const { return fromLocation; }
std::string ChainOfCustody::getToLocation() const { return toLocation; }
std::string ChainOfCustody::getNotes() const { return notes; }

void ChainOfCustody::setCustodyId(int id) { custodyId = id; }
void ChainOfCustody::setNotes(const std::string& n) { notes = n; }

std::ostream& operator<<(std::ostream& out, const ChainOfCustody& rec) {
    out << "  " << rec.actionDate << " | " << rec.action
        << " | " << rec.fromLocation << " -> " << rec.toLocation
        << " | " << rec.notes;
    return out;
}
