# 🍱 LunchCraft

**LunchCraft** is a lightweight, cross-platform desktop application for building meals, managing ingredients, and calculating nutritional values and production costs.

Built with **C++20**, **Qt 6**, and **PostgreSQL**.

<p align="center">
  <img width="900" alt="LunchCraft application screenshot" src="https://github.com/user-attachments/assets/99ad8561-5d66-4314-a87d-643bebd32a9b" />
</p>

---

## ✨ Features

- **Meal Constructor** — Create complex meals using available ingredients, adjust portion weights in real time, and automatically calculate total calories and production costs.
- **Ingredient Catalog** — Manage ingredients with categories, nutritional values, prices per 100g, and image previews stored as binary data (`BYTEA`).
- **Search & Filtering** — Filter ingredients by category and search saved meal templates by title.
- **Automated Database Initialization** — Automatically checks for the target PostgreSQL database (`lunchcraft_db`), creates it if necessary, and applies versioned schema migrations.
- **Transactional Integrity** — Ensures atomic creation and updating of meal compositions with foreign key constraints (`ON DELETE RESTRICT` / `ON DELETE CASCADE`).

## 🛠️ Tech Stack

| Component | Technology |
|:--|:--|
| Language | C++20 |
| GUI Framework | Qt 6 |
| Qt Modules | Qt6::Widgets, Qt6::Sql |
| Database | PostgreSQL |
| Database Driver | QPSQL |
| Build System | CMake 3.21+ |

## 📁 Project Structure

```text
LunchCraft/
├── CMakeLists.txt
├── src/
│   ├── main.cpp
│   ├── core.h
│   ├── Models.h
│   ├── QtInit.h
│   ├── QtInit.cpp
│   ├── initBD.h
│   ├── initBD.cpp
│   ├── DatabaseManager.h
│   ├── DatabaseManager.cpp
│   ├── interface.h
│   ├── interface.cpp
│   └── external/
│       └── Windows DLL dependencies
└── README.md
```

### Core Components

| File | Description |
|:--|:--|
| `CMakeLists.txt` | Cross-platform build configuration and automatic Windows DLL/plugin deployment. |
| `src/main.cpp` | Application entry point and startup orchestration. |
| `src/core.h` | Application constants and common Qt includes. |
| `src/Models.h` | Data structures: `Ingredient`, `LunchItem`, and `LunchTemplate`. |
| `src/QtInit.h/.cpp` | QApplication initialization and custom focus styling. |
| `src/initBD.h/.cpp` | Database creation and schema migration management. |
| `src/DatabaseManager.h/.cpp` | Transactional CRUD operations for PostgreSQL. |
| `src/interface.h/.cpp` | Main application window, meal constructor, and ingredient catalog. |
| `src/external/` | Local Windows DLL dependencies for Qt and PostgreSQL. |

## 🗄️ Database

LunchCraft uses PostgreSQL as its primary data storage system.

On the first launch, the application automatically checks the database configuration, creates the target database if necessary, and applies the required schema migrations.

**Default database name:** `lunchcraft_db`

### Database Tables

| Table | Description |
|:--|:--|
| `ingredients` | Stores ingredient information, categories, nutritional values, price per 100g, and PNG image data (`BYTEA`). |
| `lunch_templates` | Stores saved meal compositions, descriptions, final selling prices, and creation timestamps. |
| `schema_migrations` | Tracks applied database schema migrations to ensure consistent database versions. |

## 🚀 Build & Run

### Prerequisites

Make sure the following dependencies are installed:

- C++20-compatible compiler.
- CMake 3.21 or newer.
- Qt 6 with `Widgets` and `Sql` modules.
- PostgreSQL.
- Qt PostgreSQL driver (`QPSQL`).
- PostgreSQL client libraries.

### Configuration

Before building, configure the database connection in:

`src/main.cpp`

Update `LunchCraft::DbConfig` with your PostgreSQL connection settings.

Make sure PostgreSQL is running and the configured user has sufficient privileges to create the application database if it does not already exist.

### Build with CMake

```bash
cmake -B build
cmake --build build
```

Run the resulting executable from the build output directory.

> **Note for Windows:** The project includes local DLL dependencies in `src/external/`. CMake handles the deployment of the required Qt libraries and plugins.

## 🌐 Cross-Platform Support

LunchCraft is designed as a cross-platform desktop application using Qt 6 and CMake.

The build configuration supports platform-specific dependency handling and deployment.

Actual availability depends on the installed compiler, Qt version, PostgreSQL libraries, and platform-specific dependencies.
