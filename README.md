# Digital Forensics Evidence Manager

A menu-driven C++17 console application, backed by an embedded SQLite
database, for tracking forensic cases, evidence (digital & physical),
investigators, and chain-of-custody events.

## Build & Run

Requires `g++` (C++17) and the SQLite3 development library.

```bash
# Ubuntu/Debian, if not already installed:
sudo apt-get install libsqlite3-dev

make          # builds ./dfem
make run      # builds and runs
make clean    # removes build artifacts and the forensics.db file
```

The app creates `forensics.db` in the working directory on first run and
applies `schema.sql` automatically (safe to re-run; uses `CREATE TABLE
IF NOT EXISTS`).

## Project Layout

```
DFEM/
├── schema.sql              # normalized (3NF) relational schema
├── include/                # class headers
│   ├── Evidence.h              # abstract base (supertype)
│   ├── DigitalEvidence.h       # derived subtype
│   ├── PhysicalEvidence.h      # derived subtype
│   ├── Investigator.h
│   ├── Case.h
│   ├── ChainOfCustody.h
│   └── DatabaseManager.h       # SQLite wrapper (RAII)
├── src/                    # implementations + main.cpp (CLI)
└── Makefile
```

## Where each C++ concept lives

| Concept                | Location |
|-------------------------|----------|
| Classes                 | All of `include/*.h` |
| Constructor (overloaded)| Every class has a default + parameterized constructor |
| Destructor               | Every class; `Evidence::~Evidence()` is `virtual` |
| Encapsulation             | All data members are `private`, accessed via getters/setters |
| Friend function           | `operator==`/`operator<<` on `Evidence`; `printAuditLine()` on `Investigator`; `printCaseSummary()` on `Case` |
| Dynamic (virtual) function| `Evidence::displayDetails()` / `getCategory()`, overridden in `DigitalEvidence` and `PhysicalEvidence` |
| Getter / Setter           | Every class |
| Function overloading      | `Evidence` constructors; `DatabaseManager::searchEvidence(int)`, `searchEvidence(string)`, `searchEvidence(string,string)` |
| Operator overloading      | `Evidence::operator==`, `operator<<`, `operator<`; `Investigator::operator==`, `operator<<`; `Case::operator<<`; `ChainOfCustody::operator<<`; `PhysicalEvidence::operator<` |
| Inheritance                | `DigitalEvidence : public Evidence`, `PhysicalEvidence : public Evidence` |

## Where each DBMS concept lives

- **Keys / constraints**: `schema.sql` — primary keys, candidate keys
  (`badge_number`, `case_number`, `evidence_tag` are all `UNIQUE`),
  foreign keys, `CHECK` constraints.
- **EER specialization/generalization**: `Evidence` (supertype) with
  `DigitalEvidence` / `PhysicalEvidence` (disjoint subtypes), reduced to
  tables sharing a primary key that is also a foreign key back to `Evidence`.
- **Weak entity**: `ChainOfCustody` is existence-dependent on `Evidence`
  (`ON DELETE CASCADE`).
- **Normalization**: `EvidenceCategory` was factored out of `Evidence`
  during 3NF normalization to remove a transitive dependency
  (`category_description` depended on `category_name`, not on
  `evidence_id`). See the accompanying report for the full derivation.
- **Relational algebra**: `DatabaseManager::searchEvidence()` overloads
  implement different `σ` (selection) predicates; `printCaseReport()`
  implements a `π` (projection) over a multi-way `⋈` (join) of `Evidence
  ⋈ EvidenceCategory ⋈ Investigators`.
