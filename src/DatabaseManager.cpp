#include "DatabaseManager.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>

// Shared column list used by every query that must reconstruct a
// polymorphic Evidence object (base row + whichever subtype row exists).
static const char* EVIDENCE_JOIN_SELECT =
    "SELECT e.evidence_id, e.case_id, e.evidence_tag, e.description, e.date_collected, "
    "       e.collected_by, e.storage_location, e.hash_value, e.status, ec.category_name, "
    "       d.file_name, d.file_type, d.file_size_kb, d.hash_algorithm, d.source_device, "
    "       p.weight_grams, p.dimensions, p.condition_notes, p.container_type "
    "FROM Evidence e "
    "JOIN EvidenceCategory ec ON e.category_id = ec.category_id "
    "LEFT JOIN DigitalEvidence d ON e.evidence_id = d.evidence_id "
    "LEFT JOIN PhysicalEvidence p ON e.evidence_id = p.evidence_id ";

// ---- Constructor / Destructor (RAII around sqlite3*) ----
DatabaseManager::DatabaseManager(const std::string& dbPath) : db(nullptr), dbPath(dbPath) {
    int rc = sqlite3_open(dbPath.c_str(), &db);
    if (rc != SQLITE_OK) {
        std::cerr << "Failed to open database: " << sqlite3_errmsg(db) << "\n";
        db = nullptr;
    } else {
        sqlite3_exec(db, "PRAGMA foreign_keys = ON;", nullptr, nullptr, nullptr);
    }
}

DatabaseManager::~DatabaseManager() {
    if (db) {
        sqlite3_close(db);
    }
}

bool DatabaseManager::initializeSchema(const std::string& schemaFilePath) {
    std::ifstream file(schemaFilePath);
    if (!file.is_open()) {
        std::cerr << "Could not open schema file: " << schemaFilePath << "\n";
        return false;
    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string sql = buffer.str();

    char* errMsg = nullptr;
    int rc = sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &errMsg);
    if (rc != SQLITE_OK) {
        std::cerr << "Schema init error: " << (errMsg ? errMsg : "unknown") << "\n";
        sqlite3_free(errMsg);
        return false;
    }
    return true;
}

// ===================== Investigators =====================
int DatabaseManager::addInvestigator(const Investigator& inv) {
    const char* sql =
        "INSERT INTO Investigators (badge_number, first_name, last_name, department, email, phone) "
        "VALUES (?, ?, ?, ?, ?, ?);";
    sqlite3_stmt* stmt = nullptr;
    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    sqlite3_bind_text(stmt, 1, inv.getBadgeNumber().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, inv.getFirstName().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, inv.getLastName().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 4, inv.getDepartment().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 5, inv.getEmail().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 6, inv.getPhone().c_str(), -1, SQLITE_TRANSIENT);

    int newId = -1;
    if (sqlite3_step(stmt) == SQLITE_DONE) {
        newId = static_cast<int>(sqlite3_last_insert_rowid(db));
    } else {
        std::cerr << "addInvestigator failed: " << sqlite3_errmsg(db) << "\n";
    }
    sqlite3_finalize(stmt);
    return newId;
}

std::vector<Investigator> DatabaseManager::listInvestigators() {
    std::vector<Investigator> result;
    const char* sql = "SELECT investigator_id, badge_number, first_name, last_name, "
                       "department, email, phone FROM Investigators ORDER BY investigator_id;";
    sqlite3_stmt* stmt = nullptr;
    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        result.emplace_back(
            sqlite3_column_int(stmt, 0),
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1)),
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2)),
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3)),
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4)),
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5)),
            sqlite3_column_text(stmt, 6) ? reinterpret_cast<const char*>(sqlite3_column_text(stmt, 6)) : ""
        );
    }
    sqlite3_finalize(stmt);
    return result;
}

// ===================== Cases =====================
int DatabaseManager::addCase(const Case& c) {
    const char* sql =
        "INSERT INTO Cases (case_number, title, description, date_opened, date_closed, status, lead_investigator_id) "
        "VALUES (?, ?, ?, ?, NULLIF(?, ''), ?, ?);";
    sqlite3_stmt* stmt = nullptr;
    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    sqlite3_bind_text(stmt, 1, c.getCaseNumber().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, c.getTitle().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, c.getDescription().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 4, c.getDateOpened().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 5, c.getDateClosed().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 6, c.getStatus().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 7, c.getLeadInvestigatorId());

    int newId = -1;
    if (sqlite3_step(stmt) == SQLITE_DONE) {
        newId = static_cast<int>(sqlite3_last_insert_rowid(db));
    } else {
        std::cerr << "addCase failed: " << sqlite3_errmsg(db) << "\n";
    }
    sqlite3_finalize(stmt);
    return newId;
}

std::vector<Case> DatabaseManager::listCases() {
    std::vector<Case> result;
    const char* sql = "SELECT case_id, case_number, title, description, date_opened, "
                       "IFNULL(date_closed,''), status, lead_investigator_id FROM Cases ORDER BY case_id;";
    sqlite3_stmt* stmt = nullptr;
    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        result.emplace_back(
            sqlite3_column_int(stmt, 0),
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1)),
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2)),
            sqlite3_column_text(stmt, 3) ? reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3)) : "",
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4)),
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5)),
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 6)),
            sqlite3_column_int(stmt, 7)
        );
    }
    sqlite3_finalize(stmt);
    return result;
}

Case DatabaseManager::getCaseById(int caseId) {
    const char* sql = "SELECT case_id, case_number, title, description, date_opened, "
                       "IFNULL(date_closed,''), status, lead_investigator_id FROM Cases WHERE case_id = ?;";
    sqlite3_stmt* stmt = nullptr;
    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    sqlite3_bind_int(stmt, 1, caseId);
    Case result;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        result = Case(
            sqlite3_column_int(stmt, 0),
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1)),
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2)),
            sqlite3_column_text(stmt, 3) ? reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3)) : "",
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4)),
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5)),
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 6)),
            sqlite3_column_int(stmt, 7)
        );
    }
    sqlite3_finalize(stmt);
    return result;
}

// ===================== Evidence =====================
int DatabaseManager::addDigitalEvidence(DigitalEvidence& evidence) {
    const char* sql =
        "INSERT INTO Evidence (case_id, category_id, evidence_tag, description, date_collected, "
        "collected_by, storage_location, hash_value, status) "
        "VALUES (?, (SELECT category_id FROM EvidenceCategory WHERE category_name='Digital'), "
        "?, ?, ?, ?, ?, ?, ?);";
    sqlite3_stmt* stmt = nullptr;
    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    sqlite3_bind_int(stmt, 1, evidence.getCaseId());
    sqlite3_bind_text(stmt, 2, evidence.getEvidenceTag().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, evidence.getDescription().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 4, evidence.getDateCollected().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 5, evidence.getCollectedBy());
    sqlite3_bind_text(stmt, 6, evidence.getStorageLocation().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 7, evidence.getHashValue().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 8, evidence.getStatus().c_str(), -1, SQLITE_TRANSIENT);

    if (sqlite3_step(stmt) != SQLITE_DONE) {
        std::cerr << "addDigitalEvidence (base) failed: " << sqlite3_errmsg(db) << "\n";
        sqlite3_finalize(stmt);
        return -1;
    }
    sqlite3_finalize(stmt);
    int newId = static_cast<int>(sqlite3_last_insert_rowid(db));
    evidence.setEvidenceId(newId);

    const char* sql2 = "INSERT INTO DigitalEvidence (evidence_id, file_name, file_type, "
                        "file_size_kb, hash_algorithm, source_device) VALUES (?, ?, ?, ?, ?, ?);";
    sqlite3_prepare_v2(db, sql2, -1, &stmt, nullptr);
    sqlite3_bind_int(stmt, 1, newId);
    sqlite3_bind_text(stmt, 2, evidence.getFileName().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, evidence.getFileType().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_double(stmt, 4, evidence.getFileSizeKb());
    sqlite3_bind_text(stmt, 5, evidence.getHashAlgorithm().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 6, evidence.getSourceDevice().c_str(), -1, SQLITE_TRANSIENT);
    if (sqlite3_step(stmt) != SQLITE_DONE) {
        std::cerr << "addDigitalEvidence (subtype) failed: " << sqlite3_errmsg(db) << "\n";
    }
    sqlite3_finalize(stmt);
    return newId;
}

int DatabaseManager::addPhysicalEvidence(PhysicalEvidence& evidence) {
    const char* sql =
        "INSERT INTO Evidence (case_id, category_id, evidence_tag, description, date_collected, "
        "collected_by, storage_location, hash_value, status) "
        "VALUES (?, (SELECT category_id FROM EvidenceCategory WHERE category_name='Physical'), "
        "?, ?, ?, ?, ?, ?, ?);";
    sqlite3_stmt* stmt = nullptr;
    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    sqlite3_bind_int(stmt, 1, evidence.getCaseId());
    sqlite3_bind_text(stmt, 2, evidence.getEvidenceTag().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, evidence.getDescription().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 4, evidence.getDateCollected().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 5, evidence.getCollectedBy());
    sqlite3_bind_text(stmt, 6, evidence.getStorageLocation().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 7, evidence.getHashValue().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 8, evidence.getStatus().c_str(), -1, SQLITE_TRANSIENT);

    if (sqlite3_step(stmt) != SQLITE_DONE) {
        std::cerr << "addPhysicalEvidence (base) failed: " << sqlite3_errmsg(db) << "\n";
        sqlite3_finalize(stmt);
        return -1;
    }
    sqlite3_finalize(stmt);
    int newId = static_cast<int>(sqlite3_last_insert_rowid(db));
    evidence.setEvidenceId(newId);

    const char* sql2 = "INSERT INTO PhysicalEvidence (evidence_id, weight_grams, dimensions, "
                        "condition_notes, container_type) VALUES (?, ?, ?, ?, ?);";
    sqlite3_prepare_v2(db, sql2, -1, &stmt, nullptr);
    sqlite3_bind_int(stmt, 1, newId);
    sqlite3_bind_double(stmt, 2, evidence.getWeightGrams());
    sqlite3_bind_text(stmt, 3, evidence.getDimensions().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 4, evidence.getConditionNotes().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 5, evidence.getContainerType().c_str(), -1, SQLITE_TRANSIENT);
    if (sqlite3_step(stmt) != SQLITE_DONE) {
        std::cerr << "addPhysicalEvidence (subtype) failed: " << sqlite3_errmsg(db) << "\n";
    }
    sqlite3_finalize(stmt);
    return newId;
}

std::unique_ptr<Evidence> DatabaseManager::rowToEvidencePtr(sqlite3_stmt* stmt) const {
    int evidenceId       = sqlite3_column_int(stmt, 0);
    int caseId            = sqlite3_column_int(stmt, 1);
    std::string tag       = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
    std::string desc      = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
    std::string dateCol    = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4));
    int collectedBy       = sqlite3_column_int(stmt, 5);
    std::string storage   = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 6));
    std::string hash      = sqlite3_column_text(stmt, 7) ? reinterpret_cast<const char*>(sqlite3_column_text(stmt, 7)) : "";
    std::string status    = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 8));
    std::string category  = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 9));

    if (category == "Digital") {
        std::string fileName = sqlite3_column_text(stmt, 10) ? reinterpret_cast<const char*>(sqlite3_column_text(stmt, 10)) : "";
        std::string fileType = sqlite3_column_text(stmt, 11) ? reinterpret_cast<const char*>(sqlite3_column_text(stmt, 11)) : "";
        double sizeKb = sqlite3_column_double(stmt, 12);
        std::string algo = sqlite3_column_text(stmt, 13) ? reinterpret_cast<const char*>(sqlite3_column_text(stmt, 13)) : "";
        std::string device = sqlite3_column_text(stmt, 14) ? reinterpret_cast<const char*>(sqlite3_column_text(stmt, 14)) : "";
        return std::make_unique<DigitalEvidence>(evidenceId, caseId, tag, desc, dateCol, collectedBy,
                                                   storage, hash, status, fileName, fileType, sizeKb, algo, device);
    } else {
        double weight = sqlite3_column_double(stmt, 15);
        std::string dims = sqlite3_column_text(stmt, 16) ? reinterpret_cast<const char*>(sqlite3_column_text(stmt, 16)) : "";
        std::string cond = sqlite3_column_text(stmt, 17) ? reinterpret_cast<const char*>(sqlite3_column_text(stmt, 17)) : "";
        std::string container = sqlite3_column_text(stmt, 18) ? reinterpret_cast<const char*>(sqlite3_column_text(stmt, 18)) : "";
        return std::make_unique<PhysicalEvidence>(evidenceId, caseId, tag, desc, dateCol, collectedBy,
                                                     storage, hash, status, weight, dims, cond, container);
    }
}

std::vector<std::unique_ptr<Evidence>> DatabaseManager::listEvidenceForCase(int caseId) {
    return searchEvidence(caseId); // reuse overload
}

// ---- Overloaded search functions ----
std::vector<std::unique_ptr<Evidence>> DatabaseManager::searchEvidence(int caseId) {
    std::vector<std::unique_ptr<Evidence>> result;
    std::string sql = std::string(EVIDENCE_JOIN_SELECT) + "WHERE e.case_id = ? ORDER BY e.evidence_id;";
    sqlite3_stmt* stmt = nullptr;
    sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
    sqlite3_bind_int(stmt, 1, caseId);
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        result.push_back(rowToEvidencePtr(stmt));
    }
    sqlite3_finalize(stmt);
    return result;
}

std::vector<std::unique_ptr<Evidence>> DatabaseManager::searchEvidence(const std::string& evidenceTag) {
    std::vector<std::unique_ptr<Evidence>> result;
    std::string sql = std::string(EVIDENCE_JOIN_SELECT) + "WHERE e.evidence_tag = ?;";
    sqlite3_stmt* stmt = nullptr;
    sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
    sqlite3_bind_text(stmt, 1, evidenceTag.c_str(), -1, SQLITE_TRANSIENT);
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        result.push_back(rowToEvidencePtr(stmt));
    }
    sqlite3_finalize(stmt);
    return result;
}

std::vector<std::unique_ptr<Evidence>> DatabaseManager::searchEvidence(const std::string& fromDate,
                                                                         const std::string& toDate) {
    std::vector<std::unique_ptr<Evidence>> result;
    std::string sql = std::string(EVIDENCE_JOIN_SELECT) +
                       "WHERE e.date_collected BETWEEN ? AND ? ORDER BY e.date_collected;";
    sqlite3_stmt* stmt = nullptr;
    sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
    sqlite3_bind_text(stmt, 1, fromDate.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, toDate.c_str(), -1, SQLITE_TRANSIENT);
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        result.push_back(rowToEvidencePtr(stmt));
    }
    sqlite3_finalize(stmt);
    return result;
}

// ===================== Chain of Custody =====================
int DatabaseManager::addCustodyRecord(const ChainOfCustody& rec) {
    const char* sql =
        "INSERT INTO ChainOfCustody (evidence_id, investigator_id, action, action_date, "
        "from_location, to_location, notes) VALUES (?, ?, ?, ?, ?, ?, ?);";
    sqlite3_stmt* stmt = nullptr;
    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    sqlite3_bind_int(stmt, 1, rec.getEvidenceId());
    sqlite3_bind_int(stmt, 2, rec.getInvestigatorId());
    sqlite3_bind_text(stmt, 3, rec.getAction().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 4, rec.getActionDate().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 5, rec.getFromLocation().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 6, rec.getToLocation().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 7, rec.getNotes().c_str(), -1, SQLITE_TRANSIENT);

    int newId = -1;
    if (sqlite3_step(stmt) == SQLITE_DONE) {
        newId = static_cast<int>(sqlite3_last_insert_rowid(db));
    } else {
        std::cerr << "addCustodyRecord failed: " << sqlite3_errmsg(db) << "\n";
    }
    sqlite3_finalize(stmt);

    // Also bump the evidence status to reflect the latest action
    const char* upd = "UPDATE Evidence SET status = ? WHERE evidence_id = ?;";
    sqlite3_prepare_v2(db, upd, -1, &stmt, nullptr);
    std::string newStatus = rec.getAction() == "Analyzed" ? "In Analysis" :
                             rec.getAction() == "Released"  ? "Released"    :
                             rec.getAction() == "Stored"     ? "Stored"      : "Collected";
    sqlite3_bind_text(stmt, 1, newStatus.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 2, rec.getEvidenceId());
    sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return newId;
}

std::vector<ChainOfCustody> DatabaseManager::getCustodyTrail(int evidenceId) {
    std::vector<ChainOfCustody> result;
    const char* sql = "SELECT custody_id, evidence_id, investigator_id, action, action_date, "
                       "IFNULL(from_location,''), IFNULL(to_location,''), IFNULL(notes,'') "
                       "FROM ChainOfCustody WHERE evidence_id = ? ORDER BY action_date;";
    sqlite3_stmt* stmt = nullptr;
    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    sqlite3_bind_int(stmt, 1, evidenceId);
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        result.emplace_back(
            sqlite3_column_int(stmt, 0),
            sqlite3_column_int(stmt, 1),
            sqlite3_column_int(stmt, 2),
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3)),
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4)),
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5)),
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 6)),
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 7))
        );
    }
    sqlite3_finalize(stmt);
    return result;
}

// ===================== Reporting =====================
void DatabaseManager::printCaseReport(int caseId) {
    Case c = getCaseById(caseId);
    if (c.getCaseId() == 0) {
        std::cout << "No such case.\n";
        return;
    }
    printCaseSummary(c); // friend function usage

    // Relational algebra equivalent:
    // pi(tag, description, status) ( sigma(case_id = X) (Evidence) JOIN EvidenceCategory )
    const char* sql =
        "SELECT e.evidence_tag, e.description, e.status, ec.category_name, i.first_name, i.last_name "
        "FROM Evidence e "
        "JOIN EvidenceCategory ec ON e.category_id = ec.category_id "
        "JOIN Investigators i ON e.collected_by = i.investigator_id "
        "WHERE e.case_id = ? ORDER BY e.evidence_id;";
    sqlite3_stmt* stmt = nullptr;
    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    sqlite3_bind_int(stmt, 1, caseId);

    std::cout << std::left << std::setw(14) << "Tag" << std::setw(28) << "Description"
              << std::setw(10) << "Category" << std::setw(14) << "Status" << "Collected By\n";
    std::cout << std::string(80, '-') << "\n";
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        std::cout << std::left
                   << std::setw(14) << reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0))
                   << std::setw(28) << reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1))
                   << std::setw(10) << reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3))
                   << std::setw(14) << reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2))
                   << reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4)) << " "
                   << reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5)) << "\n";
    }
    sqlite3_finalize(stmt);
}

// ===================== Utility =====================
std::string DatabaseManager::simpleHash(const std::string& input) {
    // Simplified demo hash (FNV-1a style, 64-bit) -- NOT a substitute for
    // a real forensic hash (MD5/SHA-256) in a production system.
    uint64_t hash = 14695981039346656037ULL;
    for (char c : input) {
        hash ^= static_cast<uint64_t>(static_cast<unsigned char>(c));
        hash *= 1099511628211ULL;
    }
    std::stringstream ss;
    ss << std::hex << std::setw(16) << std::setfill('0') << hash;
    return ss.str();
}
