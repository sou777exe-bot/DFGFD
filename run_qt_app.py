"""
run_qt_app.py — Main Entry Point for GymStore Pro (Qt6 Desktop Application)
"""

import sys
import os

# Ensure current directory is on PYTHONPATH
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from PySide6.QtWidgets import QApplication
from PySide6.QtCore import Qt

from gymstore.models import init_db, seed_if_empty
from gymstore.styles import QSS_STYLESHEET
from gymstore.main_window import MainWindow


def main():
    # 1. Initialize SQLite Database & Seed Data
    init_db()
    seed_if_empty()

    # 2. Qt Application Setup
    app = QApplication(sys.argv)
    app.setApplicationName("GymStore Pro")
    app.setOrganizationName("GymStore")

    # Apply modern styling
    app.setStyleSheet(QSS_STYLESHEET)

    # 3. Create & Show Main Window
    window = MainWindow()
    window.show()

    sys.exit(app.exec())


if __name__ == "__main__":
    main()
