-- =====================================================================
-- Digital Forensics Evidence Manager - Database Schema (SQLite)
-- Normalized to 3NF. Demonstrates EER specialization (Evidence ->
-- DigitalEvidence / PhysicalEvidence) reduced to relational schemas.
-- =====================================================================

PRAGMA foreign_keys = ON;

-- ---------------------------------------------------------------------
-- Investigators : entity set with badge_number as a candidate key
-- ---------------------------------------------------------------------
CREATE TABLE IF NOT EXISTS Investigators (
    investigator_id INTEGER PRIMARY KEY AUTOINCREMENT,
    badge_number     TEXT NOT NULL UNIQUE,
    first_name       TEXT NOT NULL,
    last_name        TEXT NOT NULL,
    department       TEXT NOT NULL,
    email            TEXT NOT NULL UNIQUE,
    phone            TEXT
);

-- ---------------------------------------------------------------------
-- Cases : each case has one lead investigator (FK)
-- ---------------------------------------------------------------------
CREATE TABLE IF NOT EXISTS Cases (
    case_id               INTEGER PRIMARY KEY AUTOINCREMENT,
    case_number           TEXT NOT NULL UNIQUE,
    title                 TEXT NOT NULL,
    description           TEXT,
    date_opened           TEXT NOT NULL,
    date_closed           TEXT,
    status                TEXT NOT NULL CHECK (status IN ('Open','Closed','Archived')) DEFAULT 'Open',
    lead_investigator_id  INTEGER NOT NULL,
    FOREIGN KEY (lead_investigator_id) REFERENCES Investigators(investigator_id)
);

-- ---------------------------------------------------------------------
-- EvidenceCategory : lookup table pulled out during 3NF normalization
-- (category_description depended transitively on category_name, not on
-- the evidence's key, so it was removed from Evidence -> here).
-- ---------------------------------------------------------------------
CREATE TABLE IF NOT EXISTS EvidenceCategory (
    category_id          INTEGER PRIMARY KEY AUTOINCREMENT,
    category_name        TEXT NOT NULL UNIQUE,
    category_description TEXT
);

-- ---------------------------------------------------------------------
-- Evidence : supertype entity (EER generalization) common to every
-- piece of evidence regardless of category.
-- ---------------------------------------------------------------------
CREATE TABLE IF NOT EXISTS Evidence (
    evidence_id      INTEGER PRIMARY KEY AUTOINCREMENT,
    case_id          INTEGER NOT NULL,
    category_id      INTEGER NOT NULL,
    evidence_tag     TEXT NOT NULL UNIQUE,
    description      TEXT NOT NULL,
    date_collected   TEXT NOT NULL,
    collected_by     INTEGER NOT NULL,
    storage_location TEXT NOT NULL,
    hash_value       TEXT,
    status           TEXT NOT NULL CHECK (status IN
                       ('Collected','In Analysis','Stored','Released','Destroyed')) DEFAULT 'Collected',
    FOREIGN KEY (case_id)      REFERENCES Cases(case_id),
    FOREIGN KEY (category_id)  REFERENCES EvidenceCategory(category_id),
    FOREIGN KEY (collected_by) REFERENCES Investigators(investigator_id)
);

-- ---------------------------------------------------------------------
-- DigitalEvidence : subtype (disjoint specialization of Evidence).
-- PK is also FK to Evidence -> reduction of ISA relationship to tables.
-- ---------------------------------------------------------------------
CREATE TABLE IF NOT EXISTS DigitalEvidence (
    evidence_id     INTEGER PRIMARY KEY,
    file_name       TEXT NOT NULL,
    file_type       TEXT NOT NULL,
    file_size_kb    REAL NOT NULL,
    hash_algorithm  TEXT NOT NULL DEFAULT 'SHA-256',
    source_device   TEXT,
    FOREIGN KEY (evidence_id) REFERENCES Evidence(evidence_id) ON DELETE CASCADE
);

-- ---------------------------------------------------------------------
-- PhysicalEvidence : subtype (disjoint specialization of Evidence).
-- ---------------------------------------------------------------------
CREATE TABLE IF NOT EXISTS PhysicalEvidence (
    evidence_id     INTEGER PRIMARY KEY,
    weight_grams    REAL,
    dimensions      TEXT,
    condition_notes TEXT,
    container_type  TEXT,
    FOREIGN KEY (evidence_id) REFERENCES Evidence(evidence_id) ON DELETE CASCADE
);

-- ---------------------------------------------------------------------
-- ChainOfCustody : weak entity set, existence-dependent on Evidence.
-- Records every transfer/handling event (audit trail).
-- ---------------------------------------------------------------------
CREATE TABLE IF NOT EXISTS ChainOfCustody (
    custody_id      INTEGER PRIMARY KEY AUTOINCREMENT,
    evidence_id     INTEGER NOT NULL,
    investigator_id INTEGER NOT NULL,
    action          TEXT NOT NULL CHECK (action IN
                      ('Collected','Transferred','Analyzed','Stored','Released')),
    action_date     TEXT NOT NULL,
    from_location   TEXT,
    to_location     TEXT,
    notes           TEXT,
    FOREIGN KEY (evidence_id)     REFERENCES Evidence(evidence_id) ON DELETE CASCADE,
    FOREIGN KEY (investigator_id) REFERENCES Investigators(investigator_id)
);

-- Seed lookup data
INSERT OR IGNORE INTO EvidenceCategory (category_name, category_description) VALUES
 ('Digital',      'Electronic evidence: files, disk images, logs, mobile data'),
 ('Physical',     'Tangible objects: devices, media, weapons, documents in physical form');
