"""
╔══════════════════════════════════════════════════════╗
║          GymStore Manager — Desktop GUI App          ║
║   Membership & Caisse  +  Clothing Store Inventory   ║
╚══════════════════════════════════════════════════════╝
Built with Python 3 + Tkinter (no extra installs needed)
"""

import tkinter as tk
from tkinter import ttk, messagebox, simpledialog
from datetime import datetime
from dataclasses import dataclass, field
from typing import List, Optional
import tkinter.font as tkfont

# ─────────────────────────── THEME COLORS ──────────────────────────
BG        = "#0f1117"
SIDEBAR   = "#1a1d27"
CARD      = "#1e2130"
ACCENT    = "#6c63ff"
ACCENT2   = "#00d4aa"
DANGER    = "#ff4757"
WARNING   = "#ffa502"
TEXT      = "#e8eaf6"
SUBTEXT   = "#8892b0"
BORDER    = "#2a2d3e"
WHITE     = "#ffffff"
GREEN     = "#2ecc71"
ROW_ODD   = "#1e2130"
ROW_EVEN  = "#232640"

# ───────────────────────────── DATA MODELS ─────────────────────────

@dataclass
class PaymentRecord:
    date: str
    amount: float
    description: str

@dataclass
class Member:
    id: int
    name: str
    phone: str
    email: str
    membership_type: str   # Basic / Standard / Premium
    active: bool = True
    join_date: str = ""
    total_paid: float = 0.0
    payments: List[PaymentRecord] = field(default_factory=list)

    FEES = {"Basic": 30.0, "Standard": 60.0, "Premium": 100.0}

    def monthly_fee(self):
        return self.FEES.get(self.membership_type, 0.0)

    def pay_subscription(self):
        fee = self.monthly_fee()
        self.total_paid += fee
        self.payments.append(PaymentRecord(today(), fee, f"Subscription – {self.membership_type}"))
        return fee

    def pay_custom(self, amount, desc):
        self.total_paid += amount
        self.payments.append(PaymentRecord(today(), amount, desc))
        return amount

@dataclass
class ClothingItem:
    id: int
    name: str
    category: str
    size: str
    color: str
    price: float
    stock: int
    total_sold: int = 0

    def sell(self, qty):
        if qty > self.stock:
            raise ValueError(f"Only {self.stock} units in stock.")
        self.stock    -= qty
        self.total_sold += qty
        return qty * self.price

    def restock(self, qty):
        self.stock += qty

@dataclass
class SaleRecord:
    date: str
    sku_id: int
    item_name: str
    quantity: int
    unit_price: float
    total: float

@dataclass
class LedgerEntry:
    date: str
    category: str
    description: str
    amount: float          # + credit  / − debit
    balance: float

# ─────────────────────────── DATA STORE ────────────────────────────

class Store:
    """Central in-memory data store."""
    _member_id = 1001
    _sku_id    = 2001

    def __init__(self):
        self.members:  List[Member]      = []
        self.items:    List[ClothingItem] = []
        self.sales:    List[SaleRecord]  = []
        self.ledger:   List[LedgerEntry] = []
        self.balance:  float             = 0.0
        self._seed()

    # ── Caisse ─────────────────────────────────────────────────────
    def credit(self, category, desc, amount):
        self.balance += amount
        self.ledger.append(LedgerEntry(today(), category, desc, amount, self.balance))

    def debit(self, desc, amount):
        self.balance -= amount
        self.ledger.append(LedgerEntry(today(), "Expense", desc, -amount, self.balance))

    # ── Members ────────────────────────────────────────────────────
    def add_member(self, name, phone, email, mtype):
        m = Member(self._member_id, name, phone, email, mtype, join_date=today())
        Store._member_id += 1
        self.members.append(m)
        return m

    def find_member(self, mid) -> Optional[Member]:
        return next((m for m in self.members if m.id == mid), None)

    # ── Inventory ──────────────────────────────────────────────────
    def add_item(self, name, category, size, color, price, stock):
        item = ClothingItem(self._sku_id, name, category, size, color, price, stock)
        Store._sku_id += 1
        self.items.append(item)
        return item

    def find_item(self, iid) -> Optional[ClothingItem]:
        return next((i for i in self.items if i.id == iid), None)

    def process_sale(self, iid, qty):
        item = self.find_item(iid)
        if not item:
            raise ValueError("Item not found.")
        revenue = item.sell(qty)
        sr = SaleRecord(today(), item.id, item.name, qty, item.price, revenue)
        self.sales.append(sr)
        self.credit("Clothing Sale", f"Sale: {item.name} ×{qty}", revenue)
        return revenue

    # ── Seed Data ──────────────────────────────────────────────────
    def _seed(self):
        m1 = self.add_member("Alice Martin",   "0612345678", "alice@email.com",  "Premium")
        m2 = self.add_member("Bob Dupont",     "0623456789", "bob@email.com",    "Standard")
        m3 = self.add_member("Clara Rousseau", "0634567890", "clara@email.com",  "Basic")
        m4 = self.add_member("David Lefebvre", "0645678901", "david@email.com",  "Premium")
        for m in [m1, m1, m2, m3, m4]:
            self.credit("Membership Fee", f"Sub: {m.name}", m.pay_subscription())

        self.add_item("Running T-Shirt",  "T-Shirts", "M",  "Red",   89.90, 25)
        self.add_item("Running T-Shirt",  "T-Shirts", "L",  "Blue",  89.90, 18)
        self.add_item("Gym Shorts",       "Shorts",   "M",  "Black",129.00, 30)
        self.add_item("Sports Hoodie",    "Hoodies",  "XL", "Gray",  249.00,  3)
        self.add_item("Yoga Leggings",    "Leggings", "S",  "Pink",  199.00, 12)
        self.add_item("Compression Socks","Socks",    "L",  "White",  39.50, 50)
        self.add_item("Track Jacket",     "Jackets",  "M",  "Navy",  349.00,  2)

        self.process_sale(2001, 3)
        self.process_sale(2003, 5)
        self.debit("Electricity – November", 450.0)

def today():
    return datetime.now().strftime("%d/%m/%Y")

# ───────────────────────────── WIDGETS ─────────────────────────────

def styled_btn(parent, text, cmd, color=ACCENT, fg=WHITE, width=18):
    btn = tk.Button(parent, text=text, command=cmd,
                    bg=color, fg=fg, activebackground=color,
                    activeforeground=WHITE, relief="flat",
                    font=("Segoe UI", 10, "bold"),
                    cursor="hand2", padx=12, pady=7, width=width,
                    bd=0, highlightthickness=0)
    btn.bind("<Enter>", lambda e: btn.config(bg=_lighten(color)))
    btn.bind("<Leave>", lambda e: btn.config(bg=color))
    return btn

def _lighten(hex_color):
    """Return a slightly lighter shade of a hex color."""
    h = hex_color.lstrip("#")
    r, g, b = int(h[0:2],16), int(h[2:4],16), int(h[4:6],16)
    r, g, b = min(255, r+30), min(255, g+30), min(255, b+30)
    return f"#{r:02x}{g:02x}{b:02x}"

def make_tree(parent, columns, col_widths, height=14):
    style = ttk.Style()
    style.theme_use("clam")
    style.configure("Dark.Treeview",
                    background=CARD, foreground=TEXT,
                    fieldbackground=CARD, rowheight=28,
                    font=("Segoe UI", 10))
    style.configure("Dark.Treeview.Heading",
                    background=ACCENT, foreground=WHITE,
                    font=("Segoe UI", 10, "bold"), relief="flat")
    style.map("Dark.Treeview", background=[("selected", ACCENT)])

    frame = tk.Frame(parent, bg=CARD)
    sb = tk.Scrollbar(frame, orient="vertical", bg=SIDEBAR, troughcolor=SIDEBAR)
    tree = ttk.Treeview(frame, columns=columns, show="headings",
                        style="Dark.Treeview", height=height,
                        yscrollcommand=sb.set, selectmode="browse")
    sb.config(command=tree.yview)
    for col, w in zip(columns, col_widths):
        tree.heading(col, text=col)
        tree.column(col, width=w, anchor="w")
    tree.tag_configure("odd",  background=ROW_ODD)
    tree.tag_configure("even", background=ROW_EVEN)
    tree.pack(side="left", fill="both", expand=True)
    sb.pack(side="right", fill="y")
    return frame, tree

def label_entry(parent, text, row, default="", width=28):
    tk.Label(parent, text=text, bg=CARD, fg=SUBTEXT,
             font=("Segoe UI", 10)).grid(row=row, column=0, sticky="w", pady=4, padx=8)
    var = tk.StringVar(value=default)
    e = tk.Entry(parent, textvariable=var, bg=SIDEBAR, fg=TEXT,
                 insertbackground=WHITE, relief="flat",
                 font=("Segoe UI", 10), width=width,
                 highlightthickness=1, highlightbackground=BORDER,
                 highlightcolor=ACCENT)
    e.grid(row=row, column=1, sticky="ew", pady=4, padx=8)
    return var

def label_combo(parent, text, row, values, default=None, width=26):
    tk.Label(parent, text=text, bg=CARD, fg=SUBTEXT,
             font=("Segoe UI", 10)).grid(row=row, column=0, sticky="w", pady=4, padx=8)
    var = tk.StringVar(value=default or values[0])
    cb = ttk.Combobox(parent, textvariable=var, values=values,
                      state="readonly", width=width, font=("Segoe UI", 10))
    cb.grid(row=row, column=1, sticky="ew", pady=4, padx=8)
    return var

def card_frame(parent, title="", pady=10, padx=10):
    outer = tk.Frame(parent, bg=BG)
    outer.pack(fill="both", expand=True, padx=16, pady=12)
    if title:
        tk.Label(outer, text=title, bg=BG, fg=TEXT,
                 font=("Segoe UI", 15, "bold")).pack(anchor="w", pady=(0, 10))
    inner = tk.Frame(outer, bg=CARD, bd=0, highlightthickness=1,
                     highlightbackground=BORDER)
    inner.pack(fill="both", expand=True, pady=pady, padx=padx)
    return outer, inner

def stat_card(parent, title, value, color=ACCENT, col=0):
    f = tk.Frame(parent, bg=color, bd=0)
    f.grid(row=0, column=col, padx=8, pady=8, sticky="nsew")
    parent.columnconfigure(col, weight=1)
    tk.Label(f, text=title, bg=color, fg=WHITE,
             font=("Segoe UI", 9)).pack(anchor="w", padx=12, pady=(10,2))
    tk.Label(f, text=value, bg=color, fg=WHITE,
             font=("Segoe UI", 18, "bold")).pack(anchor="w", padx=12, pady=(0,10))
    return f

def popup_form(parent, title, fields, on_submit):
    """Generic modal dialog for data entry."""
    win = tk.Toplevel(parent)
    win.title(title)
    win.configure(bg=CARD)
    win.resizable(False, False)
    win.grab_set()

    tk.Label(win, text=title, bg=CARD, fg=ACCENT,
             font=("Segoe UI", 13, "bold")).grid(
             row=0, column=0, columnspan=2, pady=(14,8), padx=14)

    vars_ = {}
    for i, (label, ftype, opts) in enumerate(fields, start=1):
        if ftype == "entry":
            vars_[label] = label_entry(win, label, i, opts if opts else "")
        elif ftype == "combo":
            vars_[label] = label_combo(win, label, i, opts)
        elif ftype == "spin":
            tk.Label(win, text=label, bg=CARD, fg=SUBTEXT,
                     font=("Segoe UI", 10)).grid(row=i, column=0, sticky="w", pady=4, padx=8)
            var = tk.StringVar(value=str(opts[0]))
            sp = tk.Spinbox(win, from_=opts[1], to=opts[2],
                            textvariable=var, bg=SIDEBAR, fg=TEXT,
                            insertbackground=WHITE, relief="flat",
                            font=("Segoe UI", 10), width=28,
                            highlightthickness=1, highlightbackground=BORDER)
            sp.grid(row=i, column=1, sticky="ew", pady=4, padx=8)
            vars_[label] = var

    btn_f = tk.Frame(win, bg=CARD)
    btn_f.grid(row=len(fields)+1, column=0, columnspan=2, pady=12)
    styled_btn(btn_f, "✔  Submit", lambda: on_submit(vars_, win), color=GREEN, width=14).pack(side="left", padx=6)
    styled_btn(btn_f, "✖  Cancel", win.destroy, color=DANGER, width=14).pack(side="left", padx=6)

    win.update_idletasks()
    x = parent.winfo_rootx() + (parent.winfo_width()  - win.winfo_width())  // 2
    y = parent.winfo_rooty() + (parent.winfo_height() - win.winfo_height()) // 2
    win.geometry(f"+{x}+{y}")

# ─────────────────────────── PAGES ─────────────────────────────────

class DashboardPage(tk.Frame):
    def __init__(self, parent, store: Store):
        super().__init__(parent, bg=BG)
        self.store = store
        self._build()

    def _build(self):
        tk.Label(self, text="📊  Dashboard", bg=BG, fg=TEXT,
                 font=("Segoe UI", 18, "bold")).pack(anchor="w", padx=20, pady=(18,8))

        # ── Stats row ────────────────────────────────────────────
        stats = tk.Frame(self, bg=BG)
        stats.pack(fill="x", padx=20, pady=4)

        s = self.store
        active = sum(1 for m in s.members if m.active)
        total_items = sum(i.stock for i in s.items)
        total_sales = sum(sr.total for sr in s.sales)

        stat_card(stats, "Active Members",    str(active),              color="#6c63ff", col=0)
        stat_card(stats, "Caisse Balance",    f"{s.balance:.2f} MAD",   color="#00d4aa", col=1)
        stat_card(stats, "Clothing Sales",    f"{total_sales:.2f} MAD", color="#ff6b81", col=2)
        stat_card(stats, "Items in Stock",    str(total_items),          color="#f39c12", col=3)

        # ── Recent ledger ────────────────────────────────────────
        _, inner = card_frame(self, "📒  Recent Transactions", pady=8, padx=8)
        cols  = ("Date", "Category", "Description", "Amount (MAD)", "Balance (MAD)")
        widths= (95, 130, 240, 120, 120)
        tf, tree = make_tree(inner, cols, widths, height=10)
        tf.pack(fill="both", expand=True, padx=6, pady=6)

        for i, e in enumerate(reversed(self.store.ledger[-20:])):
            tag = "odd" if i % 2 == 0 else "even"
            color_tag = "credit" if e.amount > 0 else "debit"
            tree.insert("", "end", values=(
                e.date, e.category, e.description,
                f"{e.amount:+.2f}", f"{e.balance:.2f}"
            ), tags=(tag,))
        tree.tag_configure("credit", foreground=GREEN)
        tree.tag_configure("debit",  foreground=DANGER)

# ───────────────────────────────────────────────────────────────────

class MembersPage(tk.Frame):
    def __init__(self, parent, store: Store):
        super().__init__(parent, bg=BG)
        self.store = store
        self._build()

    def _build(self):
        # Title + search bar
        top = tk.Frame(self, bg=BG)
        top.pack(fill="x", padx=20, pady=(16,4))
        tk.Label(top, text="👥  Members", bg=BG, fg=TEXT,
                 font=("Segoe UI", 18, "bold")).pack(side="left")

        self.search_var = tk.StringVar()
        self.search_var.trace_add("write", lambda *_: self._refresh())
        se = tk.Entry(top, textvariable=self.search_var, bg=SIDEBAR, fg=TEXT,
                      insertbackground=WHITE, relief="flat",
                      font=("Segoe UI", 10), width=22,
                      highlightthickness=1, highlightbackground=BORDER,
                      highlightcolor=ACCENT)
        se.pack(side="right", padx=(0,0))
        tk.Label(top, text="🔍  Search:", bg=BG, fg=SUBTEXT,
                 font=("Segoe UI", 10)).pack(side="right", padx=(12,4))

        # Buttons
        btn_f = tk.Frame(self, bg=BG)
        btn_f.pack(fill="x", padx=20, pady=6)
        styled_btn(btn_f, "➕  Add Member",        self._add,         color=GREEN).pack(side="left", padx=4)
        styled_btn(btn_f, "💳  Pay Subscription",  self._pay_sub,     color=ACCENT).pack(side="left", padx=4)
        styled_btn(btn_f, "💰  Custom Payment",    self._pay_custom,  color=ACCENT2).pack(side="left", padx=4)
        styled_btn(btn_f, "✏️  Edit",              self._edit,        color=WARNING).pack(side="left", padx=4)
        styled_btn(btn_f, "🚫  Deactivate",        self._deactivate,  color=DANGER).pack(side="left", padx=4)

        # Table
        _, inner = card_frame(self, "", pady=6, padx=6)
        cols   = ("ID","Name","Phone","Email","Type","Status","Joined","Total Paid")
        widths = (60, 160, 115, 190, 90, 80, 95, 110)
        tf, self.tree = make_tree(inner, cols, widths, height=16)
        tf.pack(fill="both", expand=True, padx=4, pady=4)
        self._refresh()

    def _refresh(self):
        q = self.search_var.get().lower()
        for row in self.tree.get_children():
            self.tree.delete(row)
        for i, m in enumerate(self.store.members):
            if q and q not in m.name.lower() and q not in m.email.lower():
                continue
            tag = "odd" if i % 2 == 0 else "even"
            status_fg = GREEN if m.active else DANGER
            self.tree.insert("", "end", iid=str(m.id), tags=(tag,), values=(
                m.id, m.name, m.phone, m.email,
                m.membership_type,
                "Active" if m.active else "Inactive",
                m.join_date, f"{m.total_paid:.2f} MAD"
            ))

    def _selected_member(self):
        sel = self.tree.selection()
        if not sel:
            messagebox.showwarning("Select a member", "Please click a member row first.")
            return None
        return self.store.find_member(int(sel[0]))

    def _add(self):
        fields = [
            ("Full Name",   "entry", ""),
            ("Phone",       "entry", ""),
            ("Email",       "entry", ""),
            ("Membership",  "combo", ["Basic – 30 MAD/mo","Standard – 60 MAD/mo","Premium – 100 MAD/mo"]),
        ]
        def submit(vars_, win):
            name  = vars_["Full Name"].get().strip()
            phone = vars_["Phone"].get().strip()
            email = vars_["Email"].get().strip()
            mtype = vars_["Membership"].get().split(" ")[0]
            if not name:
                messagebox.showerror("Error", "Name is required.", parent=win); return
            self.store.add_member(name, phone, email, mtype)
            win.destroy()
            self._refresh()
            messagebox.showinfo("Done", f"Member '{name}' added!")
        popup_form(self, "Add New Member", fields, submit)

    def _pay_sub(self):
        m = self._selected_member()
        if not m: return
        if not m.active:
            messagebox.showerror("Inactive", "This member is not active."); return
        fee = m.pay_subscription()
        self.store.credit("Membership Fee", f"Sub: {m.name}", fee)
        self._refresh()
        messagebox.showinfo("Payment Recorded",
                            f"✔ {fee:.2f} MAD subscription recorded for {m.name}.\n"
                            f"Caisse Balance: {self.store.balance:.2f} MAD")

    def _pay_custom(self):
        m = self._selected_member()
        if not m: return
        fields = [
            ("Amount (MAD)", "spin", (50, 1, 100000)),
            ("Description",  "entry", ""),
        ]
        def submit(vars_, win):
            try:
                amount = float(vars_["Amount (MAD)"].get())
            except ValueError:
                messagebox.showerror("Error", "Invalid amount.", parent=win); return
            desc = vars_["Description"].get().strip() or "Custom payment"
            m.pay_custom(amount, desc)
            self.store.credit("Other", f"{desc} ({m.name})", amount)
            win.destroy()
            self._refresh()
            messagebox.showinfo("Done", f"✔ {amount:.2f} MAD recorded.\nBalance: {self.store.balance:.2f} MAD")
        popup_form(self, f"Custom Payment – {m.name}", fields, submit)

    def _edit(self):
        m = self._selected_member()
        if not m: return
        fields = [
            ("Full Name",  "entry", m.name),
            ("Phone",      "entry", m.phone),
            ("Email",      "entry", m.email),
            ("Membership", "combo", ["Basic – 30 MAD/mo","Standard – 60 MAD/mo","Premium – 100 MAD/mo"]),
        ]
        def submit(vars_, win):
            m.name  = vars_["Full Name"].get().strip() or m.name
            m.phone = vars_["Phone"].get().strip()     or m.phone
            m.email = vars_["Email"].get().strip()     or m.email
            m.membership_type = vars_["Membership"].get().split(" ")[0]
            win.destroy()
            self._refresh()
        popup_form(self, f"Edit – {m.name}", fields, submit)

    def _deactivate(self):
        m = self._selected_member()
        if not m: return
        if messagebox.askyesno("Confirm", f"Deactivate '{m.name}'?"):
            m.active = False
            self._refresh()

# ───────────────────────────────────────────────────────────────────

class InventoryPage(tk.Frame):
    def __init__(self, parent, store: Store):
        super().__init__(parent, bg=BG)
        self.store = store
        self._build()

    def _build(self):
        top = tk.Frame(self, bg=BG)
        top.pack(fill="x", padx=20, pady=(16,4))
        tk.Label(top, text="👕  Clothing Inventory", bg=BG, fg=TEXT,
                 font=("Segoe UI", 18, "bold")).pack(side="left")

        btn_f = tk.Frame(self, bg=BG)
        btn_f.pack(fill="x", padx=20, pady=6)
        styled_btn(btn_f, "➕  Add Item",    self._add,      color=GREEN).pack(side="left", padx=4)
        styled_btn(btn_f, "🛒  Sell",        self._sell,     color=ACCENT).pack(side="left", padx=4)
        styled_btn(btn_f, "📦  Restock",     self._restock,  color=ACCENT2).pack(side="left", padx=4)
        styled_btn(btn_f, "💲  Update Price", self._price,   color=WARNING).pack(side="left", padx=4)
        styled_btn(btn_f, "🗑️  Remove",      self._remove,   color=DANGER).pack(side="left", padx=4)

        _, inner = card_frame(self, "", pady=6, padx=6)
        cols   = ("ID","Name","Category","Size","Color","Price (MAD)","Stock","Sold")
        widths = (55, 160, 110, 60, 90, 110, 70, 70)
        tf, self.tree = make_tree(inner, cols, widths, height=16)
        tf.pack(fill="both", expand=True, padx=4, pady=4)
        self._refresh()

    def _refresh(self):
        for row in self.tree.get_children():
            self.tree.delete(row)
        for i, item in enumerate(self.store.items):
            tag = "odd" if i % 2 == 0 else "even"
            low = item.stock <= 5
            self.tree.insert("", "end", iid=str(item.id), tags=(tag,), values=(
                item.id, item.name, item.category, item.size, item.color,
                f"{item.price:.2f}", item.stock, item.total_sold
            ))
            if low:
                self.tree.item(str(item.id), tags=(tag, "low"))
        self.tree.tag_configure("low", foreground=WARNING)

    def _selected_item(self):
        sel = self.tree.selection()
        if not sel:
            messagebox.showwarning("Select item", "Please click an inventory row first.")
            return None
        return self.store.find_item(int(sel[0]))

    def _add(self):
        fields = [
            ("Item Name",    "entry", ""),
            ("Category",     "combo", ["T-Shirts","Shorts","Hoodies","Leggings","Jackets","Socks","Other"]),
            ("Size",         "combo", ["XS","S","M","L","XL","XXL","Universal"]),
            ("Color",        "entry", ""),
            ("Price (MAD)",  "spin",  (99, 1, 100000)),
            ("Initial Stock","spin",  (10, 0, 10000)),
        ]
        def submit(vars_, win):
            name  = vars_["Item Name"].get().strip()
            if not name:
                messagebox.showerror("Error","Name is required.", parent=win); return
            cat   = vars_["Category"].get()
            size  = vars_["Size"].get()
            color = vars_["Color"].get().strip() or "N/A"
            price = float(vars_["Price (MAD)"].get())
            stock = int(vars_["Initial Stock"].get())
            item  = self.store.add_item(name, cat, size, color, price, stock)
            win.destroy()
            self._refresh()
            messagebox.showinfo("Done", f"✔ Item '{name}' added (SKU #{item.id})")
        popup_form(self, "Add Inventory Item", fields, submit)

    def _sell(self):
        item = self._selected_item()
        if not item: return
        fields = [("Quantity", "spin", (1, 1, item.stock if item.stock > 0 else 1))]
        def submit(vars_, win):
            qty = int(vars_["Quantity"].get())
            try:
                revenue = self.store.process_sale(item.id, qty)
                win.destroy()
                self._refresh()
                messagebox.showinfo("Sale Recorded",
                                    f"✔ Sold {qty}× {item.name}\n"
                                    f"Revenue: {revenue:.2f} MAD\n"
                                    f"Caisse: {self.store.balance:.2f} MAD")
            except ValueError as e:
                messagebox.showerror("Error", str(e), parent=win)
        popup_form(self, f"Sell – {item.name} (stock: {item.stock})", fields, submit)

    def _restock(self):
        item = self._selected_item()
        if not item: return
        fields = [("Add Quantity", "spin", (10, 1, 10000))]
        def submit(vars_, win):
            qty = int(vars_["Add Quantity"].get())
            item.restock(qty)
            win.destroy()
            self._refresh()
            messagebox.showinfo("Restocked", f"✔ Stock updated to {item.stock} units.")
        popup_form(self, f"Restock – {item.name}", fields, submit)

    def _price(self):
        item = self._selected_item()
        if not item: return
        fields = [("New Price (MAD)", "spin", (item.price, 1, 100000))]
        def submit(vars_, win):
            item.price = float(vars_["New Price (MAD)"].get())
            win.destroy()
            self._refresh()
            messagebox.showinfo("Done", f"✔ Price updated to {item.price:.2f} MAD.")
        popup_form(self, f"Update Price – {item.name}", fields, submit)

    def _remove(self):
        item = self._selected_item()
        if not item: return
        if messagebox.askyesno("Confirm", f"Remove '{item.name}' from inventory?"):
            self.store.items = [i for i in self.store.items if i.id != item.id]
            self._refresh()

# ───────────────────────────────────────────────────────────────────

class SalesPage(tk.Frame):
    def __init__(self, parent, store: Store):
        super().__init__(parent, bg=BG)
        self.store = store
        self._build()

    def _build(self):
        tk.Label(self, text="🧾  Sale History", bg=BG, fg=TEXT,
                 font=("Segoe UI", 18, "bold")).pack(anchor="w", padx=20, pady=(16,8))

        _, inner = card_frame(self, "", pady=6, padx=6)
        cols   = ("Date","SKU","Item","Qty","Unit Price","Total")
        widths = (100, 60, 220, 60, 120, 120)
        tf, self.tree = make_tree(inner, cols, widths, height=18)
        tf.pack(fill="both", expand=True, padx=4, pady=4)
        self._refresh()

    def _refresh(self):
        for row in self.tree.get_children():
            self.tree.delete(row)
        grand = 0.0
        for i, s in enumerate(reversed(self.store.sales)):
            tag = "odd" if i % 2 == 0 else "even"
            self.tree.insert("", "end", tags=(tag,), values=(
                s.date, s.sku_id, s.item_name, s.quantity,
                f"{s.unit_price:.2f} MAD", f"{s.total:.2f} MAD"
            ))
            grand += s.total
        # Grand total row
        self.tree.insert("", "end", values=("","","","","TOTAL →", f"{grand:.2f} MAD"),
                         tags=("total",))
        self.tree.tag_configure("total", foreground=ACCENT, font=("Segoe UI", 10, "bold"))

# ───────────────────────────────────────────────────────────────────

class CaissePage(tk.Frame):
    def __init__(self, parent, store: Store):
        super().__init__(parent, bg=BG)
        self.store = store
        self._build()

    def _build(self):
        top = tk.Frame(self, bg=BG)
        top.pack(fill="x", padx=20, pady=(16,4))
        tk.Label(top, text="💼  Caisse / Financial Ledger", bg=BG, fg=TEXT,
                 font=("Segoe UI", 18, "bold")).pack(side="left")
        styled_btn(top, "➖  Record Expense", self._expense,
                   color=DANGER, width=20).pack(side="right")

        # Summary cards
        s = self.store
        mem_inc   = sum(e.amount for e in s.ledger if e.category == "Membership Fee" and e.amount > 0)
        sale_inc  = sum(e.amount for e in s.ledger if e.category == "Clothing Sale"  and e.amount > 0)
        expenses  = sum(-e.amount for e in s.ledger if e.amount < 0)

        sc = tk.Frame(self, bg=BG)
        sc.pack(fill="x", padx=20, pady=4)
        stat_card(sc, "Membership Income",   f"{mem_inc:.2f} MAD",  color="#6c63ff", col=0)
        stat_card(sc, "Clothing Sales",       f"{sale_inc:.2f} MAD", color="#00d4aa", col=1)
        stat_card(sc, "Total Expenses",       f"{expenses:.2f} MAD", color="#ff4757", col=2)
        stat_card(sc, "Net Balance",          f"{s.balance:.2f} MAD",color="#f39c12", col=3)

        # Full ledger table
        _, inner = card_frame(self, "📒  Full Ledger", pady=6, padx=6)
        cols   = ("Date","Category","Description","Amount (MAD)","Balance (MAD)")
        widths = (95, 140, 280, 120, 120)
        tf, self.tree = make_tree(inner, cols, widths, height=12)
        tf.pack(fill="both", expand=True, padx=4, pady=4)
        self._refresh()

    def _refresh(self):
        for row in self.tree.get_children():
            self.tree.delete(row)
        for i, e in enumerate(reversed(self.store.ledger)):
            tag = "odd" if i % 2 == 0 else "even"
            self.tree.insert("", "end", tags=(tag,), values=(
                e.date, e.category, e.description,
                f"{e.amount:+.2f}", f"{e.balance:.2f}"
            ))
        self.tree.tag_configure("odd",  foreground=GREEN   if True else GREEN)

    def _expense(self):
        fields = [
            ("Amount (MAD)", "spin",  (100, 1, 1000000)),
            ("Description",  "entry", ""),
        ]
        def submit(vars_, win):
            try:
                amount = float(vars_["Amount (MAD)"].get())
            except ValueError:
                messagebox.showerror("Error","Invalid amount.", parent=win); return
            desc = vars_["Description"].get().strip() or "Expense"
            self.store.debit(desc, amount)
            win.destroy()
            self._rebuild()
            messagebox.showinfo("Done", f"✔ Expense of {amount:.2f} MAD recorded.\n"
                                        f"Balance: {self.store.balance:.2f} MAD")
        popup_form(self, "Record Expense", fields, submit)

    def _rebuild(self):
        for w in self.winfo_children(): w.destroy()
        self._build()

# ─────────────────────────── MAIN APP ──────────────────────────────

class App(tk.Tk):
    def __init__(self):
        super().__init__()
        self.title("GymStore Manager")
        self.geometry("1200x740")
        self.minsize(1000, 640)
        self.configure(bg=BG)
        self.iconbitmap(default="")  # suppress missing .ico warning

        self.store = Store()
        self._pages = {}
        self._active_btn = None

        self._build_sidebar()
        self._build_content()
        self._show("dashboard")

    # ── Sidebar ───────────────────────────────────────────────────
    def _build_sidebar(self):
        self.sidebar = tk.Frame(self, bg=SIDEBAR, width=210)
        self.sidebar.pack(side="left", fill="y")
        self.sidebar.pack_propagate(False)

        # Logo / brand
        logo_f = tk.Frame(self.sidebar, bg=ACCENT, height=70)
        logo_f.pack(fill="x")
        logo_f.pack_propagate(False)
        tk.Label(logo_f, text="🏋️  GymStore", bg=ACCENT, fg=WHITE,
                 font=("Segoe UI", 14, "bold")).pack(expand=True)

        tk.Label(self.sidebar, text="NAVIGATION", bg=SIDEBAR, fg=SUBTEXT,
                 font=("Segoe UI", 8, "bold")).pack(anchor="w", padx=16, pady=(18,4))

        nav_items = [
            ("📊", "Dashboard",  "dashboard"),
            ("👥", "Members",    "members"),
            ("👕", "Inventory",  "inventory"),
            ("🧾", "Sales",      "sales"),
            ("💼", "Caisse",     "caisse"),
        ]
        self._nav_btns = {}
        for icon, label, key in nav_items:
            btn = self._nav_btn(f"  {icon}  {label}", key)
            self._nav_btns[key] = btn

        # Version tag
        tk.Label(self.sidebar, text="v1.0  •  Python + Tkinter",
                 bg=SIDEBAR, fg=SUBTEXT, font=("Segoe UI", 8)).pack(side="bottom", pady=12)

    def _nav_btn(self, text, key):
        btn = tk.Button(self.sidebar, text=text, anchor="w",
                        bg=SIDEBAR, fg=TEXT, activebackground=ACCENT,
                        activeforeground=WHITE, relief="flat",
                        font=("Segoe UI", 11), cursor="hand2",
                        padx=16, pady=11, bd=0, highlightthickness=0,
                        command=lambda k=key: self._show(k))
        btn.pack(fill="x", padx=0)
        btn.bind("<Enter>", lambda e, b=btn: b.config(bg=BORDER) if b != self._active_btn else None)
        btn.bind("<Leave>", lambda e, b=btn: b.config(bg=SIDEBAR) if b != self._active_btn else None)
        return btn

    # ── Content area ──────────────────────────────────────────────
    def _build_content(self):
        self.content = tk.Frame(self, bg=BG)
        self.content.pack(side="right", fill="both", expand=True)

    def _show(self, key):
        # Highlight active nav button
        if self._active_btn:
            self._active_btn.config(bg=SIDEBAR, fg=TEXT)
        self._active_btn = self._nav_btns[key]
        self._active_btn.config(bg=ACCENT, fg=WHITE)

        # Clear content
        for w in self.content.winfo_children():
            w.destroy()

        # Build page fresh (so data is always up to date)
        pages = {
            "dashboard": DashboardPage,
            "members":   MembersPage,
            "inventory": InventoryPage,
            "sales":     SalesPage,
            "caisse":    CaissePage,
        }
        page = pages[key](self.content, self.store)
        page.pack(fill="both", expand=True)

# ───────────────────────────── ENTRY ───────────────────────────────

if __name__ == "__main__":
    app = App()
    app.mainloop()
