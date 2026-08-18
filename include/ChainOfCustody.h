#ifndef CHAIN_OF_CUSTODY_H
#define CHAIN_OF_CUSTODY_H

#include <string>
#include <iostream>

/*
 * ChainOfCustody
 * --------------
 * Weak entity set: existence-dependent on Evidence (a custody record
 * cannot exist without the evidence it refers to). Its discriminator
 * is (evidence_id, action_date).
 */
class ChainOfCustody {
private:
    int custodyId;
    int evidenceId;
    int investigatorId;
    std::string action;
    std::string actionDate;
    std::string fromLocation;
    std::string toLocation;
    std::string notes;

public:
    ChainOfCustody();
    ChainOfCustody(int custodyId, int evidenceId, int investigatorId,
                    const std::string& action, const std::string& actionDate,
                    const std::string& fromLocation, const std::string& toLocation,
                    const std::string& notes);
    ~ChainOfCustody();

    int getCustodyId() const;
    int getEvidenceId() const;
    int getInvestigatorId() const;
    std::string getAction() const;
    std::string getActionDate() const;
    std::string getFromLocation() const;
    std::string getToLocation() const;
    std::string getNotes() const;

    void setCustodyId(int id);
    void setNotes(const std::string& notes);

    friend std::ostream& operator<<(std::ostream& out, const ChainOfCustody& rec);
};

#endif // CHAIN_OF_CUSTODY_H
