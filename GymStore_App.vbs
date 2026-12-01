Set WshShell = CreateObject("WScript.Shell")
WshShell.CurrentDirectory = "C:\Users\pouvi\Desktop\APP"
WshShell.Run "pythonw.exe ""C:\Users\pouvi\Desktop\APP\run_qt_app.py""", 0, False
