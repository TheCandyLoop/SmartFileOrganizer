# SmartFileOrganizer
A simple C command-line tool to organize files by type

## Features

- Scans a folder for files
- Classifies files by type:
  - Documents (`.txt`, `.pdf`)
  - Images (`.jpg`, `.png`)
  - Others
- Organizes them into structured folders inside an `Organized` folder
- Works on Windows (MinGW GCC)

---

## How to Use

1. Compile the program using GCC:

```bash
gcc file_organizer.c -o organizer.exe

organizer.exe
Enter the folder path containing your test files, for example:

C:\Users\YourName\Desktop\Testiles

The program will create an Organized folder with subfolders (Documents, Images, Others) and move the files accordingly.

Requirements

Windows OS

GCC (MinGW recommended)

Before running:

TestFiles/
    file1.txt
    image1.jpg
    notes.pdf

After running:

TestFiles/
    Organized/
        Documents/
            file1.txt
            notes.pdf
        Images/
            image1.jpg
        Others/

Author

Pankti
GitHub: ThatCandyLoop
