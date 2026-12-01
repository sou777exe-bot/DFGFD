/**
 * ============================================================
 *  GymStore Manager — Integrated Club & Clothing Store System
 * ============================================================
 *
 *  Modules:
 *    1. Membership & Financial Ledger (Caisse) System
 *       - Add / delete / search / view members
 *       - Track subscription fees and payment status
 *       - Maintain a live Caisse (cash register) balance
 *
 *    2. Clothing Store Inventory & Sales System
 *       - Add / update / remove clothing items
 *       - Record sales, auto-deduct stock, credit the Caisse
 *
 *  Author : Generated for demonstration purposes
 *  Std    : C++17
 * ============================================================
 */

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <limits>
#include <sstream>
#include <ctime>
#include <stdexcept>

// ─────────────────────────────────────────────────────────────
//  Utility helpers
// ─────────────────────────────────────────────────────────────

namespace Utils {

    /** Return current date as "DD/MM/YYYY" string. */
    std::string today() {
        std::time_t t = std::time(nullptr);
        char buf[16];
        std::strftime(buf, sizeof(buf), "%d/%m/%Y", std::localtime(&t));
        return buf;
    }

    /** Flush the input buffer after a failed read. */
    void clearInputBuffer() {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    /** Read a validated integer in [lo, hi] from stdin. */
    int getInt(const std::string& prompt, int lo, int hi) {
        int value{};
        while (true) {
            std::cout << prompt;
            if (std::cin >> value && value >= lo && value <= hi) {
                clearInputBuffer();
                return value;
            }
            clearInputBuffer();
            std::cout << "  [!] Please enter a number between "
                      << lo << " and " << hi << ".\n";
        }
    }

    /** Read a validated non-negative double from stdin. */
    double getPositiveDouble(const std::string& prompt) {
        double value{};
        while (true) {
            std::cout << prompt;
            if (std::cin >> value && value >= 0.0) {
                clearInputBuffer();
                return value;
            }
            clearInputBuffer();
            std::cout << "  [!] Please enter a valid positive number.\n";
        }
    }

    /** Read a non-empty trimmed string from stdin. */
    std::string getString(const std::string& prompt) {
        std::string s;
        while (true) {
            std::cout << prompt;
            std::getline(std::cin, s);
            // Trim leading/trailing whitespace
            size_t start = s.find_first_not_of(" \t");
            if (start != std::string::npos) {
                s = s.substr(start, s.find_last_not_of(" \t") - start + 1);
                return s;
            }
            std::cout << "  [!] Input cannot be empty.\n";
        }
    }

    /** Pretty separator line. */
    void separator(char c = '-', int width = 60) {
        std::cout << std::string(width, c) << '\n';
    }

    /** Header box. */
    void header(const std::string& title) {
        separator('=');
        int pad = (58 - static_cast<int>(title.size())) / 2;
        std::cout << "|" << std::string(pad, ' ') << title
                  << std::string(60 - 2 - pad - static_cast<int>(title.size()), ' ')
                  << "|\n";
        separator('=');
    }

    /** Pause until user presses Enter. */
    void pause() {
        std::cout << "\n  Press ENTER to continue...";
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

} // namespace Utils

// ─────────────────────────────────────────────────────────────
//  Forward declarations
// ─────────────────────────────────────────────────────────────
class Caisse;

// ─────────────────────────────────────────────────────────────
//  SECTION 1 — MEMBERSHIP & CAISSE (FINANCIAL LEDGER)
// ─────────────────────────────────────────────────────────────

/**
 * @enum MembershipType
 * Differentiates subscription tiers with different monthly fees.
 */
enum class MembershipType {
    Basic    = 1,
    Standard = 2,
    Premium  = 3
};

/** Map enum → human-readable label. */
std::string membershipLabel(MembershipType t) {
    switch (t) {
        case MembershipType::Basic:    return "Basic";
        case MembershipType::Standard: return "Standard";
        case MembershipType::Premium:  return "Premium";
    }
    return "Unknown";
}

/** Monthly fee per tier (in currency units). */
double membershipFee(MembershipType t) {
    switch (t) {
        case MembershipType::Basic:    return 30.0;
        case MembershipType::Standard: return 60.0;
        case MembershipType::Premium:  return 100.0;
    }
    return 0.0;
}

// ─────────────────────────────────────────────────────────────

/**
 * @class PaymentRecord
 * Immutable record of a single payment event.
 */
struct PaymentRecord {
    std::string date;
    double      amount;
    std::string description;

    PaymentRecord(double amt, const std::string& desc)
        : date(Utils::today()), amount(amt), description(desc) {}
};

// ─────────────────────────────────────────────────────────────

/**
 * @class Member
 * Represents a club member with subscription and payment history.
 *
 * Encapsulates all personal data and subscription state.
 * Payment history is append-only for audit purposes.
 */
class Member {
public:
    static int nextId;   ///< Auto-increment ID counter

    Member(const std::string& name,
           const std::string& phone,
           const std::string& email,
           MembershipType     type)
        : id_(nextId++),
          name_(name),
          phone_(phone),
          email_(email),
          type_(type),
          active_(true),
          joinDate_(Utils::today()),
          totalPaid_(0.0)
    {}

    // ── Accessors ────────────────────────────────────────────
    int                id()         const { return id_; }
    const std::string& name()       const { return name_; }
    const std::string& phone()      const { return phone_; }
    const std::string& email()      const { return email_; }
    MembershipType     type()       const { return type_; }
    bool               isActive()   const { return active_; }
    const std::string& joinDate()   const { return joinDate_; }
    double             totalPaid()  const { return totalPaid_; }
    double             monthlyFee() const { return membershipFee(type_); }

    const std::vector<PaymentRecord>& payments() const { return payments_; }

    // ── Mutators ─────────────────────────────────────────────
    void deactivate()                      { active_ = false; }
    void setName(const std::string& n)     { name_  = n; }
    void setPhone(const std::string& p)    { phone_ = p; }
    void setEmail(const std::string& e)    { email_ = e; }
    void setType(MembershipType t)         { type_  = t; }

    /**
     * Record a subscription payment.
     * @return amount credited (== monthlyFee())
     */
    double paySubscription() {
        double fee = monthlyFee();
        totalPaid_ += fee;
        payments_.emplace_back(fee, "Subscription payment - " + membershipLabel(type_));
        return fee;
    }

    /**
     * Record an arbitrary custom payment (e.g. late fee, locker).
     */
    double payCustom(double amount, const std::string& desc) {
        if (amount <= 0) throw std::invalid_argument("Payment amount must be positive.");
        totalPaid_ += amount;
        payments_.emplace_back(amount, desc);
        return amount;
    }

    /** Print a compact one-line summary. */
    void printSummary() const {
        std::cout << std::left
                  << std::setw(5)  << id_
                  << std::setw(22) << name_
                  << std::setw(12) << (active_ ? "Active" : "Inactive")
                  << std::setw(12) << membershipLabel(type_)
                  << std::setw(10) << std::fixed << std::setprecision(2) << totalPaid_
                  << "\n";
    }

    /** Print full member profile. */
    void printDetail() const {
        Utils::separator();
        std::cout << "  ID          : " << id_          << "\n"
                  << "  Name        : " << name_        << "\n"
                  << "  Phone       : " << phone_       << "\n"
                  << "  Email       : " << email_       << "\n"
                  << "  Membership  : " << membershipLabel(type_) << "\n"
                  << "  Monthly Fee : " << std::fixed << std::setprecision(2)
                                        << monthlyFee() << " MAD\n"
                  << "  Status      : " << (active_ ? "Active" : "Inactive") << "\n"
                  << "  Joined      : " << joinDate_    << "\n"
                  << "  Total Paid  : " << totalPaid_   << " MAD\n";
        if (!payments_.empty()) {
            Utils::separator('-', 50);
            std::cout << "  Payment History (" << payments_.size() << " entries):\n";
            for (const auto& p : payments_) {
                std::cout << "    " << p.date << "  "
                          << std::setw(10) << p.amount << " MAD  "
                          << p.description << "\n";
            }
        }
        Utils::separator();
    }

private:
    int                        id_;
    std::string                name_;
    std::string                phone_;
    std::string                email_;
    MembershipType             type_;
    bool                       active_;
    std::string                joinDate_;
    double                     totalPaid_;
    std::vector<PaymentRecord> payments_;
};

int Member::nextId = 1001; ///< IDs start at 1001

// ─────────────────────────────────────────────────────────────

/**
 * @class MemberManager
 * CRUD operations for the members collection.
 */
class MemberManager {
public:
    /**
     * Add a new member. Returns reference to created member.
     */
    Member& addMember(const std::string& name,
                      const std::string& phone,
                      const std::string& email,
                      MembershipType     type)
    {
        members_.emplace_back(name, phone, email, type);
        return members_.back();
    }

    /**
     * Find member by ID. Returns nullptr if not found.
     */
    Member* findById(int id) {
        for (auto& m : members_)
            if (m.id() == id) return &m;
        return nullptr;
    }

    /**
     * Search members by name fragment (case-insensitive).
     */
    std::vector<Member*> searchByName(const std::string& query) {
        std::string q = toLower(query);
        std::vector<Member*> results;
        for (auto& m : members_) {
            if (toLower(m.name()).find(q) != std::string::npos)
                results.push_back(&m);
        }
        return results;
    }

    /**
     * Soft-delete: marks member as inactive.
     * @return true if found and deactivated.
     */
    bool deactivateMember(int id) {
        Member* m = findById(id);
        if (m) { m->deactivate(); return true; }
        return false;
    }

    /** All members (active + inactive). */
    const std::vector<Member>& all() const { return members_; }

    /** Active members only. */
    std::vector<Member*> activeMembers() {
        std::vector<Member*> res;
        for (auto& m : members_)
            if (m.isActive()) res.push_back(&m);
        return res;
    }

    size_t totalCount()  const { return members_.size(); }

    size_t activeCount() const {
        return static_cast<size_t>(
            std::count_if(members_.begin(), members_.end(),
                          [](const Member& m){ return m.isActive(); }));
    }

private:
    std::vector<Member> members_;

    static std::string toLower(std::string s) {
        std::transform(s.begin(), s.end(), s.begin(), ::tolower);
        return s;
    }
};

// ─────────────────────────────────────────────────────────────
//  SECTION 2 — CLOTHING STORE INVENTORY & SALES
// ─────────────────────────────────────────────────────────────

/**
 * @class ClothingItem
 * Represents one SKU in the clothing inventory.
 *
 * A SKU is uniquely identified by (name, size, color).
 * Price and stock quantity are mutable via dedicated methods.
 */
class ClothingItem {
public:
    static int nextId;

    ClothingItem(const std::string& name,
                 const std::string& category,
                 const std::string& size,
                 const std::string& color,
                 double             price,
                 int                stock)
        : id_(nextId++),
          name_(name),
          category_(category),
          size_(size),
          color_(color),
          price_(price),
          stock_(stock),
          totalSold_(0)
    {
        if (price < 0) throw std::invalid_argument("Price cannot be negative.");
        if (stock < 0) throw std::invalid_argument("Stock cannot be negative.");
    }

    // ── Accessors ────────────────────────────────────────────
    int                id()          const { return id_; }
    const std::string& name()        const { return name_; }
    const std::string& category()    const { return category_; }
    const std::string& size()        const { return size_; }
    const std::string& color()       const { return color_; }
    double             price()       const { return price_; }
    int                stock()       const { return stock_; }
    int                totalSold()   const { return totalSold_; }

    // ── Mutators ─────────────────────────────────────────────
    void setPrice(double p) {
        if (p < 0) throw std::invalid_argument("Price cannot be negative.");
        price_ = p;
    }

    /**
     * Restock: add units to inventory.
     */
    void restock(int qty) {
        if (qty <= 0) throw std::invalid_argument("Restock quantity must be positive.");
        stock_ += qty;
    }

    /**
     * Attempt to sell `qty` units.
     * @return Revenue generated (qty * price), or 0 if insufficient stock.
     * @throws std::runtime_error if stock is insufficient.
     */
    double sell(int qty) {
        if (qty <= 0) throw std::invalid_argument("Quantity must be positive.");
        if (qty > stock_) throw std::runtime_error("Insufficient stock.");
        stock_     -= qty;
        totalSold_ += qty;
        return qty * price_;
    }

    /** Print a compact one-line summary. */
    void printSummary() const {
        std::cout << std::left
                  << std::setw(5)  << id_
                  << std::setw(20) << name_
                  << std::setw(12) << category_
                  << std::setw(8)  << size_
                  << std::setw(12) << color_
                  << std::setw(10) << std::fixed << std::setprecision(2) << price_
                  << std::setw(8)  << stock_
                  << "\n";
    }

    /** Print full item profile. */
    void printDetail() const {
        Utils::separator();
        std::cout << "  SKU ID     : " << id_         << "\n"
                  << "  Name       : " << name_       << "\n"
                  << "  Category   : " << category_   << "\n"
                  << "  Size       : " << size_        << "\n"
                  << "  Color      : " << color_       << "\n"
                  << "  Price      : " << std::fixed  << std::setprecision(2)
                                       << price_      << " MAD\n"
                  << "  In Stock   : " << stock_       << " units\n"
                  << "  Total Sold : " << totalSold_   << " units\n";
        Utils::separator();
    }

private:
    int         id_;
    std::string name_;
    std::string category_;
    std::string size_;
    std::string color_;
    double      price_;
    int         stock_;
    int         totalSold_;
};

int ClothingItem::nextId = 2001; ///< SKU IDs start at 2001

// ─────────────────────────────────────────────────────────────

/**
 * @struct SaleRecord
 * Immutable record of a completed sale transaction.
 */
struct SaleRecord {
    std::string date;
    int         skuId;
    std::string itemName;
    int         quantity;
    double      unitPrice;
    double      total;

    SaleRecord(int id, const std::string& name, int qty, double unitP)
        : date(Utils::today()),
          skuId(id),
          itemName(name),
          quantity(qty),
          unitPrice(unitP),
          total(qty * unitP)
    {}
};

// ─────────────────────────────────────────────────────────────

/**
 * @class Inventory
 * Manages the clothing store stock and sale transactions.
 */
class Inventory {
public:
    /**
     * Add a new SKU to the inventory.
     * @return Reference to the created item.
     */
    ClothingItem& addItem(const std::string& name,
                          const std::string& category,
                          const std::string& size,
                          const std::string& color,
                          double             price,
                          int                stock)
    {
        items_.emplace_back(name, category, size, color, price, stock);
        return items_.back();
    }

    /**
     * Find item by SKU ID. Returns nullptr if not found.
     */
    ClothingItem* findById(int id) {
        for (auto& i : items_)
            if (i.id() == id) return &i;
        return nullptr;
    }

    /**
     * Remove an item from inventory (by SKU ID).
     * @return true if removed.
     */
    bool removeItem(int id) {
        auto it = std::find_if(items_.begin(), items_.end(),
                               [id](const ClothingItem& c){ return c.id() == id; });
        if (it == items_.end()) return false;
        items_.erase(it);
        return true;
    }

    /**
     * Execute a sale: deduct stock and record transaction.
     * @return Revenue from the sale.
     * @throws std::runtime_error if ID not found or stock insufficient.
     */
    double processSale(int skuId, int qty) {
        ClothingItem* item = findById(skuId);
        if (!item) throw std::runtime_error("Item not found (ID=" + std::to_string(skuId) + ").");
        double revenue = item->sell(qty);           // may throw on bad stock
        sales_.emplace_back(item->id(), item->name(), qty, item->price());
        totalRevenue_ += revenue;
        return revenue;
    }

    /** All inventory items. */
    const std::vector<ClothingItem>& all() const { return items_; }

    /** Items with stock <= threshold (low-stock alert). */
    std::vector<ClothingItem*> lowStock(int threshold = 5) {
        std::vector<ClothingItem*> res;
        for (auto& i : items_)
            if (i.stock() <= threshold) res.push_back(&i);
        return res;
    }

    /** All sale records. */
    const std::vector<SaleRecord>& sales() const { return sales_; }

    double totalRevenue() const { return totalRevenue_; }

private:
    std::vector<ClothingItem> items_;
    std::vector<SaleRecord>   sales_;
    double                    totalRevenue_{0.0};
};

// ─────────────────────────────────────────────────────────────
//  SECTION 3 — CAISSE (UNIFIED FINANCIAL LEDGER)
// ─────────────────────────────────────────────────────────────

/**
 * @enum LedgerCategory
 * Classifies each ledger entry for reporting purposes.
 */
enum class LedgerCategory {
    MembershipFee,
    ClothingSale,
    Expense,
    Other
};

std::string categoryLabel(LedgerCategory c) {
    switch (c) {
        case LedgerCategory::MembershipFee: return "Membership Fee";
        case LedgerCategory::ClothingSale:  return "Clothing Sale";
        case LedgerCategory::Expense:       return "Expense";
        case LedgerCategory::Other:         return "Other";
    }
    return "Unknown";
}

// ─────────────────────────────────────────────────────────────

/**
 * @struct LedgerEntry
 * One line in the financial ledger.
 */
struct LedgerEntry {
    std::string    date;
    LedgerCategory category;
    std::string    description;
    double         amount;      ///< Positive = credit, Negative = debit
    double         runningBalance;

    LedgerEntry(LedgerCategory cat,
                const std::string& desc,
                double amt,
                double balance)
        : date(Utils::today()),
          category(cat),
          description(desc),
          amount(amt),
          runningBalance(balance)
    {}
};

// ─────────────────────────────────────────────────────────────

/**
 * @class Caisse
 * Central financial ledger (cash register) for the entire application.
 *
 * Both the membership system and the clothing store feed into this
 * single Caisse so that management gets a unified financial picture.
 */
class Caisse {
public:
    Caisse() : balance_(0.0) {}

    /**
     * Credit the Caisse (income).
     */
    void credit(LedgerCategory cat, const std::string& desc, double amount) {
        if (amount <= 0) throw std::invalid_argument("Credit amount must be positive.");
        balance_ += amount;
        ledger_.emplace_back(cat, desc, amount, balance_);
    }

    /**
     * Debit the Caisse (expense / withdrawal).
     */
    void debit(const std::string& desc, double amount) {
        if (amount <= 0) throw std::invalid_argument("Debit amount must be positive.");
        balance_ -= amount;
        ledger_.emplace_back(LedgerCategory::Expense, desc, -amount, balance_);
    }

    double balance() const { return balance_; }

    const std::vector<LedgerEntry>& ledger() const { return ledger_; }

    /** Total income by category. */
    double totalByCategory(LedgerCategory cat) const {
        double sum = 0.0;
        for (const auto& e : ledger_)
            if (e.category == cat && e.amount > 0)
                sum += e.amount;
        return sum;
    }

    /** Print the full ledger as a formatted table. */
    void printLedger() const {
        Utils::header("  CAISSE LEDGER");
        std::cout << std::left
                  << std::setw(12) << "Date"
                  << std::setw(18) << "Category"
                  << std::setw(28) << "Description"
                  << std::setw(12) << "Amount"
                  << "Balance\n";
        Utils::separator();
        for (const auto& e : ledger_) {
            std::cout << std::left
                      << std::setw(12) << e.date
                      << std::setw(18) << categoryLabel(e.category)
                      << std::setw(28) << e.description.substr(0, 26)
                      << std::right
                      << std::setw(10) << std::fixed << std::setprecision(2) << e.amount
                      << "   "
                      << std::setw(10) << e.runningBalance
                      << "\n";
        }
        Utils::separator();
        std::cout << "  Current Balance : "
                  << std::fixed << std::setprecision(2) << balance_ << " MAD\n";
        Utils::separator('=');
    }

    /** Print financial summary report. */
    void printSummary() const {
        Utils::header("FINANCIAL SUMMARY");
        double memberIncome  = totalByCategory(LedgerCategory::MembershipFee);
        double storeIncome   = totalByCategory(LedgerCategory::ClothingSale);
        double expenses      = 0.0;
        for (const auto& e : ledger_)
            if (e.amount < 0) expenses += -e.amount;

        double totalIncome   = memberIncome + storeIncome;

        std::cout << "  Membership Income  : " << std::fixed << std::setprecision(2)
                  << memberIncome  << " MAD\n"
                  << "  Clothing Sales     : " << storeIncome << " MAD\n"
                  << "  Total Income       : " << totalIncome  << " MAD\n"
                  << "  Total Expenses     : " << expenses     << " MAD\n";
        Utils::separator();
        std::cout << "  NET BALANCE        : " << balance_     << " MAD\n";
        Utils::separator('=');
    }

private:
    double                   balance_;
    std::vector<LedgerEntry> ledger_;
};

// ─────────────────────────────────────────────────────────────
//  SECTION 4 — APPLICATION (UI / Controller Layer)
// ─────────────────────────────────────────────────────────────

/**
 * @class Application
 * Top-level controller that wires together all subsystems and
 * provides the interactive console menu.
 *
 * Owns: MemberManager, Inventory, Caisse.
 * All UI logic lives here; business logic lives in the model classes.
 */
class Application {
public:
    Application() {
        seedDemoData();   // Pre-populate with sample data
    }

    /** Entry point: runs the main menu loop. */
    void run() {
        while (true) {
            showMainMenu();
            int choice = Utils::getInt("  Choice: ", 0, 3);
            switch (choice) {
                case 1: membershipMenu();   break;
                case 2: inventoryMenu();    break;
                case 3: financialMenu();    break;
                case 0: goodbye();          return;
            }
        }
    }

private:
    MemberManager members_;
    Inventory     inventory_;
    Caisse        caisse_;

    // ── Main Menu ────────────────────────────────────────────

    void showMainMenu() {
        Utils::header("GymStore Manager v1.0");
        std::cout
            << "  [1]  Membership & Financial Ledger (Caisse)\n"
            << "  [2]  Clothing Store Inventory & Sales\n"
            << "  [3]  Financial Reports\n"
            << "  [0]  Exit\n";
        Utils::separator();
    }

    // ── Membership Sub-Menu ───────────────────────────────────

    void membershipMenu() {
        while (true) {
            Utils::header("MEMBERSHIP MANAGEMENT");
            std::cout
                << "  [1]  Add New Member\n"
                << "  [2]  View All Members\n"
                << "  [3]  View Active Members\n"
                << "  [4]  Search Member by Name\n"
                << "  [5]  View Member Details\n"
                << "  [6]  Record Subscription Payment\n"
                << "  [7]  Record Custom Payment\n"
                << "  [8]  Edit Member Info\n"
                << "  [9]  Deactivate Member\n"
                << "  [0]  Back to Main Menu\n";
            Utils::separator();

            int choice = Utils::getInt("  Choice: ", 0, 9);
            switch (choice) {
                case 1: addMember();              break;
                case 2: listAllMembers();         break;
                case 3: listActiveMembers();      break;
                case 4: searchMember();           break;
                case 5: viewMemberDetail();       break;
                case 6: recordSubscription();     break;
                case 7: recordCustomPayment();    break;
                case 8: editMember();             break;
                case 9: deactivateMember();       break;
                case 0: return;
            }
        }
    }

    void addMember() {
        Utils::header("ADD NEW MEMBER");
        std::string name  = Utils::getString("  Full Name  : ");
        std::string phone = Utils::getString("  Phone      : ");
        std::string email = Utils::getString("  Email      : ");

        std::cout << "  Membership Type:\n"
                  << "    [1] Basic    (30 MAD/month)\n"
                  << "    [2] Standard (60 MAD/month)\n"
                  << "    [3] Premium  (100 MAD/month)\n";
        int t = Utils::getInt("  Choice: ", 1, 3);
        MembershipType type = static_cast<MembershipType>(t);

        Member& m = members_.addMember(name, phone, email, type);
        std::cout << "\n  ✓ Member added successfully! ID: " << m.id() << "\n";
        Utils::pause();
    }

    void listAllMembers() {
        Utils::header("ALL MEMBERS (" + std::to_string(members_.totalCount()) + ")");
        printMemberTableHeader();
        for (const auto& m : members_.all())
            m.printSummary();
        Utils::separator();
        Utils::pause();
    }

    void listActiveMembers() {
        auto active = members_.activeMembers();
        Utils::header("ACTIVE MEMBERS (" + std::to_string(active.size()) + ")");
        printMemberTableHeader();
        for (const auto* m : active)
            m->printSummary();
        Utils::separator();
        Utils::pause();
    }

    void searchMember() {
        Utils::header("SEARCH MEMBER");
        std::string q   = Utils::getString("  Name search: ");
        auto        res = members_.searchByName(q);
        if (res.empty()) {
            std::cout << "  No members found matching \"" << q << "\".\n";
        } else {
            std::cout << "  Found " << res.size() << " result(s):\n";
            printMemberTableHeader();
            for (const auto* m : res) m->printSummary();
        }
        Utils::separator();
        Utils::pause();
    }

    void viewMemberDetail() {
        int id = Utils::getInt("  Enter Member ID: ", 1000, 9999);
        Member* m = members_.findById(id);
        if (!m) {
            std::cout << "  [!] Member #" << id << " not found.\n";
        } else {
            m->printDetail();
        }
        Utils::pause();
    }

    void recordSubscription() {
        int id = Utils::getInt("  Enter Member ID: ", 1000, 9999);
        Member* m = members_.findById(id);
        if (!m) { std::cout << "  [!] Member not found.\n"; Utils::pause(); return; }
        if (!m->isActive()) { std::cout << "  [!] Member is inactive.\n"; Utils::pause(); return; }

        double fee = m->paySubscription();
        caisse_.credit(LedgerCategory::MembershipFee,
                       "Sub: " + m->name(),
                       fee);
        std::cout << "  ✓ Payment of " << std::fixed << std::setprecision(2)
                  << fee << " MAD recorded for " << m->name() << ".\n"
                  << "  Caisse Balance: " << caisse_.balance() << " MAD\n";
        Utils::pause();
    }

    void recordCustomPayment() {
        int id = Utils::getInt("  Enter Member ID: ", 1000, 9999);
        Member* m = members_.findById(id);
        if (!m) { std::cout << "  [!] Member not found.\n"; Utils::pause(); return; }

        double amount = Utils::getPositiveDouble("  Amount (MAD): ");
        std::string desc = Utils::getString("  Description : ");
        m->payCustom(amount, desc);
        caisse_.credit(LedgerCategory::Other, desc + " (" + m->name() + ")", amount);
        std::cout << "  ✓ Custom payment recorded.\n"
                  << "  Caisse Balance: " << caisse_.balance() << " MAD\n";
        Utils::pause();
    }

    void editMember() {
        int id = Utils::getInt("  Enter Member ID: ", 1000, 9999);
        Member* m = members_.findById(id);
        if (!m) { std::cout << "  [!] Member not found.\n"; Utils::pause(); return; }

        std::cout << "  Current Name  : " << m->name()  << "\n"
                  << "  Current Phone : " << m->phone() << "\n"
                  << "  Current Email : " << m->email() << "\n"
                  << "  (Leave blank to keep current value)\n\n";

        // Helper: update if non-empty
        auto updateField = [](const std::string& prompt,
                              const std::string& current,
                              std::function<void(const std::string&)> setter) {
            std::cout << prompt << " [" << current << "]: ";
            std::string val;
            std::getline(std::cin, val);
            if (!val.empty()) setter(val);
        };

        updateField("  New Name ", m->name(),  [&](const std::string& v){ m->setName(v);  });
        updateField("  New Phone", m->phone(), [&](const std::string& v){ m->setPhone(v); });
        updateField("  New Email", m->email(), [&](const std::string& v){ m->setEmail(v); });

        std::cout << "  Change membership type? [y/N]: ";
        char c; std::cin >> c; Utils::clearInputBuffer();
        if (c == 'y' || c == 'Y') {
            std::cout << "  [1]Basic [2]Standard [3]Premium: ";
            int t = Utils::getInt("", 1, 3);
            m->setType(static_cast<MembershipType>(t));
        }
        std::cout << "  ✓ Member updated.\n";
        Utils::pause();
    }

    void deactivateMember() {
        int id = Utils::getInt("  Enter Member ID to deactivate: ", 1000, 9999);
        if (members_.deactivateMember(id))
            std::cout << "  ✓ Member #" << id << " deactivated.\n";
        else
            std::cout << "  [!] Member #" << id << " not found.\n";
        Utils::pause();
    }

    // ── Inventory Sub-Menu ────────────────────────────────────

    void inventoryMenu() {
        while (true) {
            Utils::header("CLOTHING STORE INVENTORY");
            std::cout
                << "  [1]  Add New Item (SKU)\n"
                << "  [2]  View All Inventory\n"
                << "  [3]  View Item Details\n"
                << "  [4]  Restock Item\n"
                << "  [5]  Update Price\n"
                << "  [6]  Process Sale\n"
                << "  [7]  View Sale History\n"
                << "  [8]  Low-Stock Alert\n"
                << "  [9]  Remove Item\n"
                << "  [0]  Back to Main Menu\n";
            Utils::separator();

            int choice = Utils::getInt("  Choice: ", 0, 9);
            switch (choice) {
                case 1: addInventoryItem();    break;
                case 2: viewAllInventory();    break;
                case 3: viewItemDetail();      break;
                case 4: restockItem();         break;
                case 5: updateItemPrice();     break;
                case 6: processSale();         break;
                case 7: viewSaleHistory();     break;
                case 8: lowStockAlert();       break;
                case 9: removeItem();          break;
                case 0: return;
            }
        }
    }

    void addInventoryItem() {
        Utils::header("ADD INVENTORY ITEM");
        std::string name     = Utils::getString("  Item Name   : ");
        std::string category = Utils::getString("  Category    : ");
        std::string size     = Utils::getString("  Size (S/M/L/XL/etc.): ");
        std::string color    = Utils::getString("  Color       : ");
        double      price    = Utils::getPositiveDouble("  Price (MAD) : ");
        int         stock    = Utils::getInt("  Initial Stock: ", 0, 10000);

        try {
            ClothingItem& item = inventory_.addItem(name, category, size, color, price, stock);
            std::cout << "  ✓ Item added. SKU ID: " << item.id() << "\n";
        } catch (const std::exception& ex) {
            std::cout << "  [!] Error: " << ex.what() << "\n";
        }
        Utils::pause();
    }

    void viewAllInventory() {
        Utils::header("INVENTORY (" + std::to_string(inventory_.all().size()) + " SKUs)");
        printInventoryTableHeader();
        for (const auto& i : inventory_.all())
            i.printSummary();
        Utils::separator();
        Utils::pause();
    }

    void viewItemDetail() {
        int id = Utils::getInt("  Enter SKU ID: ", 2000, 9999);
        ClothingItem* item = inventory_.findById(id);
        if (!item) std::cout << "  [!] SKU not found.\n";
        else       item->printDetail();
        Utils::pause();
    }

    void restockItem() {
        int id = Utils::getInt("  Enter SKU ID: ", 2000, 9999);
        ClothingItem* item = inventory_.findById(id);
        if (!item) { std::cout << "  [!] SKU not found.\n"; Utils::pause(); return; }
        int qty = Utils::getInt("  Quantity to add: ", 1, 10000);
        try {
            item->restock(qty);
            std::cout << "  ✓ Restocked. New stock: " << item->stock() << " units.\n";
        } catch (const std::exception& ex) {
            std::cout << "  [!] " << ex.what() << "\n";
        }
        Utils::pause();
    }

    void updateItemPrice() {
        int id = Utils::getInt("  Enter SKU ID: ", 2000, 9999);
        ClothingItem* item = inventory_.findById(id);
        if (!item) { std::cout << "  [!] SKU not found.\n"; Utils::pause(); return; }
        double newPrice = Utils::getPositiveDouble("  New Price (MAD): ");
        try {
            item->setPrice(newPrice);
            std::cout << "  ✓ Price updated to " << std::fixed << std::setprecision(2)
                      << newPrice << " MAD.\n";
        } catch (const std::exception& ex) {
            std::cout << "  [!] " << ex.what() << "\n";
        }
        Utils::pause();
    }

    void processSale() {
        Utils::header("PROCESS SALE");
        // Show inventory for reference
        printInventoryTableHeader();
        for (const auto& i : inventory_.all())
            i.printSummary();
        Utils::separator();

        int id  = Utils::getInt("  SKU ID : ", 2000, 9999);
        int qty = Utils::getInt("  Qty    : ", 1, 10000);

        try {
            double revenue = inventory_.processSale(id, qty);
            caisse_.credit(LedgerCategory::ClothingSale,
                           "Sale SKU#" + std::to_string(id) + " x" + std::to_string(qty),
                           revenue);
            std::cout << "  ✓ Sale recorded! Revenue: "
                      << std::fixed << std::setprecision(2) << revenue << " MAD\n"
                      << "  Caisse Balance: " << caisse_.balance() << " MAD\n";
        } catch (const std::exception& ex) {
            std::cout << "  [!] Sale failed: " << ex.what() << "\n";
        }
        Utils::pause();
    }

    void viewSaleHistory() {
        const auto& sales = inventory_.sales();
        Utils::header("SALE HISTORY (" + std::to_string(sales.size()) + " transactions)");
        if (sales.empty()) {
            std::cout << "  No sales recorded yet.\n";
        } else {
            std::cout << std::left
                      << std::setw(12) << "Date"
                      << std::setw(8)  << "SKU"
                      << std::setw(22) << "Item"
                      << std::setw(6)  << "Qty"
                      << std::setw(10) << "Unit"
                      << "Total\n";
            Utils::separator();
            double grandTotal = 0.0;
            for (const auto& s : sales) {
                std::cout << std::left
                          << std::setw(12) << s.date
                          << std::setw(8)  << s.skuId
                          << std::setw(22) << s.itemName.substr(0, 20)
                          << std::setw(6)  << s.quantity
                          << std::setw(10) << std::fixed << std::setprecision(2) << s.unitPrice
                          << s.total << "\n";
                grandTotal += s.total;
            }
            Utils::separator();
            std::cout << "  Grand Total: " << std::fixed << std::setprecision(2)
                      << grandTotal << " MAD\n";
        }
        Utils::pause();
    }

    void lowStockAlert() {
        int threshold = Utils::getInt("  Alert threshold (units): ", 0, 1000);
        auto items = inventory_.lowStock(threshold);
        Utils::header("LOW STOCK ALERT (≤" + std::to_string(threshold) + " units)");
        if (items.empty()) {
            std::cout << "  All items are well-stocked.\n";
        } else {
            printInventoryTableHeader();
            for (const auto* i : items)
                i->printSummary();
        }
        Utils::pause();
    }

    void removeItem() {
        int id = Utils::getInt("  SKU ID to remove: ", 2000, 9999);
        std::cout << "  Are you sure? [y/N]: ";
        char c; std::cin >> c; Utils::clearInputBuffer();
        if (c == 'y' || c == 'Y') {
            if (inventory_.removeItem(id))
                std::cout << "  ✓ Item #" << id << " removed.\n";
            else
                std::cout << "  [!] Item not found.\n";
        } else {
            std::cout << "  Cancelled.\n";
        }
        Utils::pause();
    }

    // ── Financial Reports Sub-Menu ────────────────────────────

    void financialMenu() {
        while (true) {
            Utils::header("FINANCIAL REPORTS");
            std::cout
                << "  [1]  View Full Caisse Ledger\n"
                << "  [2]  Financial Summary\n"
                << "  [3]  Record Expense / Withdrawal\n"
                << "  [4]  Membership Statistics\n"
                << "  [0]  Back to Main Menu\n";
            Utils::separator();

            int choice = Utils::getInt("  Choice: ", 0, 4);
            switch (choice) {
                case 1: caisse_.printLedger();      Utils::pause(); break;
                case 2: caisse_.printSummary();     Utils::pause(); break;
                case 3: recordExpense();            break;
                case 4: membershipStats();          break;
                case 0: return;
            }
        }
    }

    void recordExpense() {
        Utils::header("RECORD EXPENSE");
        double amount = Utils::getPositiveDouble("  Amount (MAD): ");
        std::string desc = Utils::getString("  Description : ");
        caisse_.debit(desc, amount);
        std::cout << "  ✓ Expense of " << std::fixed << std::setprecision(2)
                  << amount << " MAD recorded.\n"
                  << "  Caisse Balance: " << caisse_.balance() << " MAD\n";
        Utils::pause();
    }

    void membershipStats() {
        Utils::header("MEMBERSHIP STATISTICS");
        size_t total  = members_.totalCount();
        size_t active = members_.activeCount();

        // Count by type
        std::map<MembershipType, int> byType;
        double totalRevenue = 0.0;
        for (const auto& m : members_.all()) {
            byType[m.type()]++;
            totalRevenue += m.totalPaid();
        }

        std::cout << "  Total Members  : " << total  << "\n"
                  << "  Active Members : " << active << "\n"
                  << "  Inactive       : " << (total - active) << "\n";
        Utils::separator();
        std::cout << "  By Membership Type:\n"
                  << "    Basic    : " << byType[MembershipType::Basic]    << " members\n"
                  << "    Standard : " << byType[MembershipType::Standard] << " members\n"
                  << "    Premium  : " << byType[MembershipType::Premium]  << " members\n";
        Utils::separator();
        std::cout << "  Total Membership Revenue Collected: "
                  << std::fixed << std::setprecision(2) << totalRevenue << " MAD\n";
        Utils::separator('=');
        Utils::pause();
    }

    // ── Shared print helpers ──────────────────────────────────

    static void printMemberTableHeader() {
        std::cout << std::left
                  << std::setw(5)  << "ID"
                  << std::setw(22) << "Name"
                  << std::setw(12) << "Status"
                  << std::setw(12) << "Type"
                  << std::setw(10) << "Paid(MAD)"
                  << "\n";
        Utils::separator();
    }

    static void printInventoryTableHeader() {
        std::cout << std::left
                  << std::setw(5)  << "ID"
                  << std::setw(20) << "Name"
                  << std::setw(12) << "Category"
                  << std::setw(8)  << "Size"
                  << std::setw(12) << "Color"
                  << std::setw(10) << "Price"
                  << std::setw(8)  << "Stock"
                  << "\n";
        Utils::separator();
    }

    // ── Goodbye ───────────────────────────────────────────────

    void goodbye() {
        Utils::header("GOODBYE");
        std::cout << "  Thank you for using GymStore Manager!\n";
        Utils::separator('=');
        std::cout << "\n";
    }

    // ── Seed Demo Data ────────────────────────────────────────
    /**
     * Pre-populate with realistic demo data so the app is
     * immediately usable without manual entry during evaluation.
     */
    void seedDemoData() {
        // Members
        auto& m1 = members_.addMember("Alice Martin",    "0612345678", "alice@email.com",   MembershipType::Premium);
        auto& m2 = members_.addMember("Bob Dupont",      "0623456789", "bob@email.com",     MembershipType::Standard);
        auto& m3 = members_.addMember("Clara Rousseau",  "0634567890", "clara@email.com",   MembershipType::Basic);
        auto& m4 = members_.addMember("David Lefebvre",  "0645678901", "david@email.com",   MembershipType::Premium);

        // Record some subscription payments
        caisse_.credit(LedgerCategory::MembershipFee, "Sub: " + m1.name(), m1.paySubscription());
        caisse_.credit(LedgerCategory::MembershipFee, "Sub: " + m1.name(), m1.paySubscription()); // 2 months
        caisse_.credit(LedgerCategory::MembershipFee, "Sub: " + m2.name(), m2.paySubscription());
        caisse_.credit(LedgerCategory::MembershipFee, "Sub: " + m3.name(), m3.paySubscription());
        caisse_.credit(LedgerCategory::MembershipFee, "Sub: " + m4.name(), m4.paySubscription());

        // Inventory items
        inventory_.addItem("Running T-Shirt",  "T-Shirts",  "M",  "Red",   89.90, 25);
        inventory_.addItem("Running T-Shirt",  "T-Shirts",  "L",  "Blue",  89.90, 18);
        inventory_.addItem("Gym Shorts",        "Shorts",    "M",  "Black", 129.0, 30);
        inventory_.addItem("Sports Hoodie",     "Hoodies",   "XL", "Gray",  249.0,  3);
        inventory_.addItem("Yoga Leggings",     "Leggings",  "S",  "Pink",  199.0, 12);
        inventory_.addItem("Compression Socks", "Socks",     "L",  "White",  39.5, 50);
        inventory_.addItem("Track Jacket",      "Jackets",   "M",  "Navy",  349.0,  2);

        // A couple of demo sales
        double rev1 = inventory_.processSale(2001, 3);  // 3x Running T-Shirt M Red
        caisse_.credit(LedgerCategory::ClothingSale, "Sale SKU#2001 x3", rev1);

        double rev2 = inventory_.processSale(2003, 5);  // 5x Gym Shorts
        caisse_.credit(LedgerCategory::ClothingSale, "Sale SKU#2003 x5", rev2);

        // One expense
        caisse_.debit("Electricity bill - November", 450.0);
    }
};

// ─────────────────────────────────────────────────────────────
//  MAIN
// ─────────────────────────────────────────────────────────────

int main() {
    // Enable UTF-8 output on Windows (for the ✓ checkmarks)
#ifdef _WIN32
    system("chcp 65001 > nul");
#endif

    try {
        Application app;
        app.run();
    } catch (const std::exception& ex) {
        std::cerr << "\n[FATAL] Unhandled exception: " << ex.what() << "\n";
        return 1;
    }
    return 0;
}
