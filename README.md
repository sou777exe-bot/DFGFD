# 🏋️ GymStore Pro — Club Membership & Clothing Store Management System

A high-performance, modern Desktop GUI application integrating **Gym Membership & Subscription Management** with a **Clothing Store Inventory & Point of Sale (POS) system**, backed by a unified **Caisse Financial Ledger**.

---

## 🚀 Quick Launch (Windows Desktop)

You can launch the application anytime in **1 click**:
- Double-click **`GymStore_App.vbs`** (silent launch without any console window)
- Or double-click **`GymStore_App.bat`**
- Or run in terminal:
  ```bash
  python run_qt_app.py
  ```

---

## 🌟 Modules & Features

### 1. 📊 Executive Dashboard
- **Live KPI Stat Cards**: Active member count, real-time Caisse cash balance, lifetime store sales revenue, and inventory health alert.
- **Interactive QtCharts**:
  - Donut chart: Members distribution by tier (Basic / Standard / Premium).
  - Bar chart: Financial breakdown (Subscription Inflows vs. Store Sales vs. Operating Expenses).
- **Recent Activity Ledger**: Chronological stream of the latest financial events.

### 2. 👥 Membership & Subscription System
- **Member Directory**: Filterable table with status badges (Active/Inactive) and membership tier pills.
- **Real-Time Search**: Instant filtering by member name, email, or telephone.
- **Add / Edit Member Modal**: Input validation for names, phone, email, tier, and notes.
- **Payment Processing**: 
  - 1-click subscription renewals (1 to 24 months auto-calculated).
  - Custom fee recording (locker rentals, personal coaching).
  - Automatically records payment to member history and credits the Caisse ledger.
- **Member Lifecycle**: Soft-deactivation and permanent deletion with confirmation safeguards.

### 3. 👕 Clothing Store Inventory Management
- **Catalog Table**: Product SKU, category, size (XS–XXL), color, unit price, stock on hand, and lifetime units sold.
- **Low Stock Indicator**: Visual badge alert when inventory reaches 5 or fewer items.
- **Add & Edit SKU**: Categorized item creation with price and initial stock validation.
- **Restock Workflow**: Quick dialog to add units to an existing SKU.

### 4. 🛒 Point of Sale (POS) & Checkout Terminal
- **Visual Catalog Selector**: Fast item list with live stock status.
- **Live Shopping Cart**: Interactive ticket with quantity spinboxes, unit prices, and line-item subtotals.
- **Change Calculator**: Automatic calculation of change due from cash tendered.
- **Automatic Sync**:
  - Decrements physical stock from `inventory`.
  - Records line items to `sales`.
  - Credits revenue to the `caisse` ledger.
- **Digital Receipt**: Instant receipt generation with summary breakdown.

### 5. 💼 Caisse & Financial Ledger System
- **Unified Ledger**: Complete audit trail of all cash inflows (subscriptions, store sales) and outflows.
- **Operating Expense Tracker**: Modal to debit cash for utilities, facility rent, inventory purchases, and repairs.
- **CSV Data Export**: Export full audit log for external accounting or Excel.

---

## 📂 Project Architecture

```
APP/
├── gymstore/                     ← Live Qt6 Python Application Package
│   ├── models.py                 ← SQLite Database ORM & Repositories
│   ├── styles.py                 ← Modern Dark QSS Theme
│   ├── main_window.py            ← QMainWindow with Sidebar & Stack
│   └── views/
│       ├── widgets.py            ← StatCards, Badges, SearchBar
│       ├── dashboard_view.py     ← Charts & KPI Dashboard
│       ├── members_view.py       ← Member Table & Payment Dialogs
│       ├── inventory_view.py     ← Inventory Catalog & Restock
│       ├── pos_view.py           ← POS Checkout & Receipts
│       └── caisse_view.py        ← Central Ledger & Expense Tracker
│
├── cpp_qt_project/               ← Pure C++ Qt6 / Qt5 Source Code
│   ├── CMakeLists.txt            ← CMake build configuration
│   ├── GymStore.pro              ← Qt Creator (qmake) project file
│   ├── main.cpp                  ← C++ Entry point
│   ├── models.h / models.cpp     ← Object-Oriented C++ Models & SQLite DB
│   └── mainwindow.h / .cpp       ← C++ Qt GUI with Signals & Slots
│
├── run_qt_app.py                 ← Launcher script
├── GymStore_App.vbs              ← Silent Windows Desktop Launcher
├── GymStore_App.bat              ← Batch Launcher
└── gymstore.db                   ← Persistent SQLite Database
```

---

## 🛠️ C++ Qt Compilation Instructions

If you wish to build the standalone native C++ Qt application from `cpp_qt_project/`:

### Option A: Using Qt Creator
1. Open **Qt Creator**.
2. Select **Open File or Project** and pick `cpp_qt_project/CMakeLists.txt` (or `GymStore.pro`).
3. Select your Desktop Qt Kit (Qt 6.x or Qt 5.15) and click **Build & Run (Ctrl + R)**.

### Option B: Using CMake & MSVC / MinGW
```bash
cd cpp_qt_project
mkdir build && cd build
cmake .. -DCMAKE_PREFIX_PATH="C:/Qt/6.x.x/msvc2019_64"
cmake --build . --config Release
./GymStorePro.exe
```
