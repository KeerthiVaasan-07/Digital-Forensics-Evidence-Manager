#ifndef DATABASE_MANAGER_H
#define DATABASE_MANAGER_H

#include <string>
#include <vector>
#include <memory>
#include <sqlite3.h>

#include "Investigator.h"
#include "Case.h"
#include "Evidence.h"
#include "DigitalEvidence.h"
#include "PhysicalEvidence.h"
#include "ChainOfCustody.h"

/*
 * DatabaseManager
 * ---------------
 * Encapsulates ALL interaction with the SQLite database behind a clean
 * C++ API. Follows RAII: the constructor opens the connection, the
 * destructor closes it -- callers never manage sqlite3* directly.
 *
 * The overloaded searchEvidence() methods are a direct C++ analogue of
 * different relational-algebra selection predicates (sigma) applied to
 * the Evidence relation:
 *   searchEvidence(caseId)            ~= sigma(case_id = X)(Evidence)
 *   searchEvidence(tag)               ~= sigma(evidence_tag = X)(Evidence)
 *   searchEvidence(from, to)          ~= sigma(date BETWEEN from AND to)(Evidence)
 */
class DatabaseManager {
private:
    sqlite3* db;
    std::string dbPath;

    // Builds a concrete Evidence subtype object from the current row of
    // a prepared statement that already joined Evidence with its
    // DigitalEvidence/PhysicalEvidence subtype table.
    std::unique_ptr<Evidence> rowToEvidencePtr(sqlite3_stmt* stmt) const;

public:
    explicit DatabaseManager(const std::string& dbPath);
    ~DatabaseManager(); // closes the sqlite3 connection (RAII)

    bool initializeSchema(const std::string& schemaFilePath);

    // ---- Investigators ----
    int addInvestigator(const Investigator& inv);
    std::vector<Investigator> listInvestigators();

    // ---- Cases ----
    int addCase(const Case& c);
    std::vector<Case> listCases();
    Case getCaseById(int caseId);

    // ---- Evidence (base + subtype tables) ----
    int addDigitalEvidence(DigitalEvidence& evidence); // sets generated id back on object
    int addPhysicalEvidence(PhysicalEvidence& evidence);
    std::vector<std::unique_ptr<Evidence>> listEvidenceForCase(int caseId);

    // ---- Overloaded search functions (function overloading) ----
    std::vector<std::unique_ptr<Evidence>> searchEvidence(int caseId);
    std::vector<std::unique_ptr<Evidence>> searchEvidence(const std::string& evidenceTag);
    std::vector<std::unique_ptr<Evidence>> searchEvidence(const std::string& fromDate,
                                                            const std::string& toDate);

    // ---- Chain of custody ----
    int addCustodyRecord(const ChainOfCustody& rec);
    std::vector<ChainOfCustody> getCustodyTrail(int evidenceId);

    // ---- Reporting (relational algebra: join + projection + selection) ----
    void printCaseReport(int caseId);

    // Utility: deterministic demo hash (NOT cryptographically secure --
    // stands in for a real SHA-256 implementation for coursework purposes)
    static std::string simpleHash(const std::string& input);
};

#endif // DATABASE_MANAGER_H
