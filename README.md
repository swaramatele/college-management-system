# College Management System

A menu-driven college record system written in C and connected to a MySQL database. The main menu opens the Employee, Course, and Student sections.

## Contributors & Contribution

- **Swara Matele:** Main program and integration of the modules.
- **Prajakta Mohite:** Course management module.
- **Khushi Deshmukh:** Student management module.
- **Grishma Bhoir:** Employee management module.
- **Sakshi Pisal and Shrushti Pisal:** MySQL database design and setup.

## What the files do

- `main.c` — connects to MySQL, provides shared input helpers, loads records, and displays the main menu. It includes the other C files, so compile `main.c` only.
- `employee.c` — employee records and employee menu.
- `course.c` — course and subject records and course menu.
- `student.c` — student records and student menu.
- `College_Database.sql` — creates the database tables and adds sample records.

## Requirements

- GCC C compiler.
- MySQL Server running on your computer.
- MySQL C development files (header and library) so GCC can build the MySQL-enabled program.

## First-time setup (do once)

### 1. Get the project

Download the ZIP from GitHub and extract it, or clone the repository. Open the extracted project folder in VS Code. The folder should contain `main.c` and `College_Database.sql`.

### 2. Create the database login

Open **Terminal → New Terminal** in VS Code and connect as your MySQL administrator:

```sh
mysql -u root -p
```

Enter your MySQL root password. At the `mysql>` prompt, paste these SQL statements:

```sql
CREATE DATABASE IF NOT EXISTS college;
CREATE USER IF NOT EXISTS 'empuser'@'localhost' IDENTIFIED BY 'emp123';
CREATE USER IF NOT EXISTS 'empuser'@'127.0.0.1' IDENTIFIED BY 'emp123';
GRANT ALL PRIVILEGES ON college.* TO 'empuser'@'localhost';
GRANT ALL PRIVILEGES ON college.* TO 'empuser'@'127.0.0.1';
EXIT;
```

These settings must match `connectDB()` in `main.c`: host `127.0.0.1`, port `3306`, database `college`, user `empuser`, and password `emp123`.

### 3. Create the tables and sample records

In the VS Code terminal, from the project folder, run:

```sh
mysql -u root -p < College_Database.sql
```

Enter your MySQL root password when prompted. This imports the schema and sample data. These database setup steps are normally needed only once per computer/database.

## Compile and run

Run the commands from the project folder. Compile again after changing the C files. You do not need to re-enter the SQL setup each time.

### Windows (PowerShell)

Update the MySQL folder path if the installed version is different:

```powershell
gcc main.c -o cms.exe -I"C:\Program Files\MySQL\MySQL Server 26.10\include" "C:\Program Files\MySQL\MySQL Server 26.10\lib\libmysql.lib"
copy "C:\Program Files\MySQL\MySQL Server 26.10\lib\libmysql.dll" .
.\cms.exe
```

The `copy` command is needed only if `libmysql.dll` is not already beside the program.

### macOS (Homebrew, Apple Silicon)

```sh
gcc -I/opt/homebrew/opt/mysql-client/include -L/opt/homebrew/opt/mysql-client/lib main.c -lmysqlclient -o college
./college
```

If Homebrew or MySQL is installed in a different location, adjust the include and library paths.

