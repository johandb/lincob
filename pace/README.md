# PACE — Data Dictionary & Application Builder

**PACE** (Professional Application Creation Environment) is a Wang VS–inspired Data Dictionary and relational CRUD code generator written entirely in COBOL for **LinCob**.

## Modules & Data Files

| Module / File | Role |
| :--- | :--- |
| `pace.cob` | Main Data Dictionary Manager (`DICTLIST.DAT`). Create, edit, and delete database definitions. |
| `pace_dict.cob` | Schema Manager for tables (`DICTTABL.DAT`) and field definitions (`DICTFLDS.DAT`). |
| `app_builder.cob` | COBOL source code generator that produces standalone `<table_name>_crud.cob` programs. |

## Field Key Types & Relationships

When defining fields in `PACE-DICT`, each field supports the following key and relationship options:

* **`J` (Primary Key):** Generates `RECORD KEY IS ...` for the indexed B-Tree file.
* **`A` (Alternate Key with Duplicates):** Generates `ALTERNATE RECORD KEY IS ... WITH DUPLICATES` (`.idx0`–`.idx7`), enabling 1-to-N relationships.
* **`U` (Unique Alternate Key):** Generates a unique `ALTERNATE RECORD KEY IS ...`.
* **`N` (Non-Key):** Regular data field (`PIC X` or `PIC 9`).
* **`RELATIE TABEL` (Foreign Key Reference):** Optional parent table name (e.g., `KLANT`). When set:
  1. The child CRUD program automatically validates that the parent key exists before saving (`WRITE` / `REWRITE`).
  2. The parent CRUD program automatically receives an **`F5=Details`** drill-down view showing all linked child records.

## Building & Running PACE

Compile all three COBOL modules into a single executable:

```bash
../lincob pace.cob pace_dict.cob app_builder.cob -o pace
./pace
```

![Pace Screenshots](pace-1.png)

![Pace Screenshots](pace-2.png)

![Pace Screenshots](pace-3.png)

![Pace Screenshots](pace-4.png)

![Pace Screenshots](pace-5.png)

![Pace Screenshots](pace-6.png)

![Pace Screenshots](pace-7.png)

![Pace Screenshots](pace-8.png)

## Step-by-Step Walkthrough: 1-to-N Relationship (`KLANT` → `ORDERS`)

### 1. Define the Parent Table (`KLANT`)
1. Select your database in `PACE` and press **`F6`** (Tables).
2. Press **`F2`** (New Table), enter **`KLANT`**, and add a description.
3. Add fields with **`F2`**:
   * `KLT-ID` — Type: `X`, Length: `5`, Dec: `0`, Key: **`J`**, Relation: *(leave empty)*
   * `KLT-NAAM` — Type: `X`, Length: `25`, Dec: `0`, Key: **`N`**, Relation: *(leave empty)*
4. Press **`ESC`** to return to the field list, then press **`F6`** (Application Builder) and **`ENTER`** to generate `klant_crud.cob`.

### 2. Define the Child Table (`ORDERS`)
1. Return to the table overview (`ESC`), press **`F2`**, and create **`ORDERS`**.
2. Add fields with **`F2`**:
   * `ORD-ID` — Type: `X`, Length: `6`, Dec: `0`, Key: **`J`**, Relation: *(leave empty)*
   * `ORD-KLANT-ID` — Type: `X`, Length: `5`, Dec: `0`, Key: **`A`**, Relation: **`KLANT`**
   * `ORD-OMSCHR` — Type: `X`, Length: `20`, Dec: `0`, Key: **`N`**, Relation: *(leave empty)*
   * `ORD-BEDRAG` — Type: `9`, Length: `5`, Dec: `2`, Key: **`N`**, Relation: *(leave empty)*
3. Press **`ESC`**, then press **`F6`** (Application Builder) and **`ENTER`** to generate `orders_crud.cob`.

### 3. Compile & Run the Generated Applications
```bash
../lincob klant_crud.cob -o klant_crud
../lincob orders_crud.cob -o orders_crud

./klant_crud
```

* Use **`F2`** in `./klant_crud` to create a customer (e.g., `K0001`).
* Select `K0001` and press **`F5`** (Details) to view linked orders or press **`F2`** inside the detail view to add new orders directly with `ORD-KLANT-ID` pre-filled and read-only.
