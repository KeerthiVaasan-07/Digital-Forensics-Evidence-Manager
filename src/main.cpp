#include <iostream>
#include <limits>
#include <vector>
#include <memory>

#include "DatabaseManager.h"
#include "Investigator.h"
#include "Case.h"
#include "DigitalEvidence.h"
#include "PhysicalEvidence.h"
#include "ChainOfCustody.h"

static int readInt(const std::string& prompt) {
    int val;
    std::cout << prompt;
    while (!(std::cin >> val)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Please enter a number: ";
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return val;
}

static double readDouble(const std::string& prompt) {
    double val;
    std::cout << prompt;
    while (!(std::cin >> val)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Please enter a number: ";
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return val;
}

static std::string readLine(const std::string& prompt) {
    std::string val;
    std::cout << prompt;
    std::getline(std::cin, val);
    return val;
}

static void addInvestigatorFlow(DatabaseManager& dbm) {
    std::cout << "\n-- Add Investigator --\n";
    std::string badge = readLine("Badge number: ");
    std::string first = readLine("First name: ");
    std::string last  = readLine("Last name: ");
    std::string dept  = readLine("Department: ");
    std::string email = readLine("Email: ");
    std::string phone = readLine("Phone: ");

    Investigator inv(0, badge, first, last, dept, email, phone); // overloaded ctor
    int id = dbm.addInvestigator(inv);
    if (id > 0) {
        inv.setInvestigatorId(id);
        std::cout << "Created investigator #" << id << "\n";
        printAuditLine(inv, "REGISTERED"); // friend function
    }
}

static void listInvestigatorsFlow(DatabaseManager& dbm) {
    std::cout << "\n-- Investigators --\n";
    for (const auto& inv : dbm.listInvestigators()) {
        std::cout << inv << "\n"; // operator<< overload
    }
}

static void addCaseFlow(DatabaseManager& dbm) {
    std::cout << "\n-- Open New Case --\n";
    std::string num   = readLine("Case number (e.g. CF-2026-014): ");
    std::string title = readLine("Title: ");
    std::string desc  = readLine("Description: ");
    std::string dateOpened = readLine("Date opened (YYYY-MM-DD): ");
    int leadId = readInt("Lead investigator ID: ");

    Case c(0, num, title, desc, dateOpened, "", "Open", leadId);
    int id = dbm.addCase(c);
    if (id > 0) std::cout << "Created case #" << id << "\n";
}

static void listCasesFlow(DatabaseManager& dbm) {
    std::cout << "\n-- Cases --\n";
    for (const auto& c : dbm.listCases()) {
        std::cout << c << "\n"; // operator<< overload
    }
}

static void addEvidenceFlow(DatabaseManager& dbm) {
    std::cout << "\n-- Add Evidence -- \n1. Digital\n2. Physical\nChoice: ";
    int choice; std::cin >> choice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    int caseId = readInt("Case ID: ");
    std::string tag = readLine("Evidence tag (unique): ");
    std::string desc = readLine("Description: ");
    std::string date = readLine("Date collected (YYYY-MM-DD): ");
    int collectedBy = readInt("Collected by (investigator ID): ");
    std::string location = readLine("Storage location: ");
    std::string hash = DatabaseManager::simpleHash(tag + desc + date); // auto-generated integrity hash

    if (choice == 1) {
        std::string fname = readLine("File name: ");
        std::string ftype = readLine("File type (e.g. .E01, .jpg, .log): ");
        double sizeKb = readDouble("File size (KB): ");
        std::string device = readLine("Source device: ");

        DigitalEvidence de(0, caseId, tag, desc, date, collectedBy, location,
                            hash, "Collected", fname, ftype, sizeKb, "SHA-256", device);
        int id = dbm.addDigitalEvidence(de);
        std::cout << "Created digital evidence #" << id << " hash=" << hash << "\n";
    } else {
        double weight = readDouble("Weight (grams): ");
        std::string dims = readLine("Dimensions: ");
        std::string cond = readLine("Condition notes: ");
        std::string container = readLine("Container type: ");

        PhysicalEvidence pe(0, caseId, tag, desc, date, collectedBy, location,
                             hash, "Collected", weight, dims, cond, container);
        int id = dbm.addPhysicalEvidence(pe);
        std::cout << "Created physical evidence #" << id << " hash=" << hash << "\n";
    }
}

static void viewCaseEvidenceFlow(DatabaseManager& dbm) {
    int caseId = readInt("\nCase ID to view evidence for: ");
    auto items = dbm.listEvidenceForCase(caseId); // vector<unique_ptr<Evidence>>
    if (items.empty()) {
        std::cout << "No evidence found for that case.\n";
        return;
    }
    std::cout << "\n-- Evidence for Case #" << caseId << " (polymorphic display) --\n";
    for (const auto& ePtr : items) {
        ePtr->displayDetails(); // dynamic (virtual) dispatch: Digital vs Physical
        std::cout << "  Category (virtual): " << ePtr->getCategory() << "\n";
        std::cout << "----\n";
    }
}

static void searchEvidenceFlow(DatabaseManager& dbm) {
    std::cout << "\n-- Search Evidence (overloaded search) --\n"
                 "1. By Case ID\n2. By Evidence Tag\n3. By Date Range\nChoice: ";
    int choice; std::cin >> choice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::vector<std::unique_ptr<Evidence>> results;
    if (choice == 1) {
        int caseId = readInt("Case ID: ");
        results = dbm.searchEvidence(caseId);              // overload #1 (int)
    } else if (choice == 2) {
        std::string tag = readLine("Evidence tag: ");
        results = dbm.searchEvidence(tag);                  // overload #2 (string)
    } else {
        std::string from = readLine("From date (YYYY-MM-DD): ");
        std::string to   = readLine("To date (YYYY-MM-DD): ");
        results = dbm.searchEvidence(from, to);              // overload #3 (string,string)
    }

    std::cout << "\nFound " << results.size() << " record(s):\n";
    for (const auto& e : results) {
        std::cout << *e << "\n"; // operator<< (base Evidence, sliced view)
    }
}

static void chainOfCustodyFlow(DatabaseManager& dbm) {
    std::cout << "\n-- Chain of Custody -- \n1. Add event\n2. View trail\nChoice: ";
    int choice; std::cin >> choice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    int evidenceId = readInt("Evidence ID: ");
    if (choice == 1) {
        int invId = readInt("Investigator ID: ");
        std::cout << "Action [Collected/Transferred/Analyzed/Stored/Released]: ";
        std::string action = readLine("");
        std::string date = readLine("Action date (YYYY-MM-DD): ");
        std::string from = readLine("From location: ");
        std::string to = readLine("To location: ");
        std::string notes = readLine("Notes: ");

        ChainOfCustody rec(0, evidenceId, invId, action, date, from, to, notes);
        int id = dbm.addCustodyRecord(rec);
        std::cout << "Recorded custody event #" << id << "\n";
    } else {
        auto trail = dbm.getCustodyTrail(evidenceId);
        std::cout << "\n-- Custody Trail for Evidence #" << evidenceId << " --\n";
        for (const auto& rec : trail) {
            std::cout << rec << "\n"; // operator<<
        }
    }
}

static void verifyIntegrityFlow(DatabaseManager& dbm) {
    std::cout << "\n-- Verify Evidence Integrity (operator== demo) --\n";
    std::string tagA = readLine("Evidence tag to check: ");
    auto matchesA = dbm.searchEvidence(tagA);
    if (matchesA.empty()) { std::cout << "Not found.\n"; return; }

    std::string tagB = readLine("Compare against evidence tag (or same tag to self-check): ");
    auto matchesB = dbm.searchEvidence(tagB);
    if (matchesB.empty()) { std::cout << "Not found.\n"; return; }

    bool same = (*matchesA[0] == *matchesB[0]); // friend operator== on Evidence
    std::cout << (same
        ? "MATCH: hashes are identical -- evidence integrity confirmed.\n"
        : "MISMATCH: hashes differ -- possible tampering or different item.\n");
}

static void caseReportFlow(DatabaseManager& dbm) {
    int caseId = readInt("\nCase ID for report: ");
    std::cout << "\n";
    dbm.printCaseReport(caseId);
}

int main() {
    std::cout << "=====================================================\n";
    std::cout << "   Digital Forensics Evidence Manager (C++ / SQLite) \n";
    std::cout << "=====================================================\n";

    DatabaseManager dbm("forensics.db"); // RAII: opens connection
    if (!dbm.initializeSchema("schema.sql")) {
        std::cerr << "Fatal: could not initialize schema.\n";
        return 1;
    }

    int choice = -1;
    while (choice != 0) {
        std::cout << "\n===================== MENU =====================\n"
                     " 1. Add Investigator\n"
                     " 2. List Investigators\n"
                     " 3. Open New Case\n"
                     " 4. List Cases\n"
                     " 5. Add Evidence (Digital/Physical)\n"
                     " 6. View Evidence for a Case (polymorphism demo)\n"
                     " 7. Search Evidence (overload demo)\n"
                     " 8. Chain of Custody (add/view)\n"
                     " 9. Verify Evidence Integrity (operator== demo)\n"
                     "10. Case Report (relational join demo)\n"
                     " 0. Exit\n"
                     "=================================================\n";
        choice = readInt("Choice: ");
        switch (choice) {
            case 1: addInvestigatorFlow(dbm); break;
            case 2: listInvestigatorsFlow(dbm); break;
            case 3: addCaseFlow(dbm); break;
            case 4: listCasesFlow(dbm); break;
            case 5: addEvidenceFlow(dbm); break;
            case 6: viewCaseEvidenceFlow(dbm); break;
            case 7: searchEvidenceFlow(dbm); break;
            case 8: chainOfCustodyFlow(dbm); break;
            case 9: verifyIntegrityFlow(dbm); break;
            case 10: caseReportFlow(dbm); break;
            case 0: std::cout << "Goodbye.\n"; break;
            default: std::cout << "Invalid choice.\n";
        }
    }
    return 0; // DatabaseManager destructor closes the DB connection here
}
