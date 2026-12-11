
CREATE DATABASE IF NOT EXISTS college;
USE college;

CREATE TABLE IF NOT EXISTS Employee (
    id INT PRIMARY KEY,
    name VARCHAR(100) NOT NULL,
    dept_id INT,
    address VARCHAR(255),
    post VARCHAR(100),
    age INT,
    salary DECIMAL(10,2),
    phone VARCHAR(20)
);

CREATE TABLE IF NOT EXISTS Course (
    id INT PRIMARY KEY,
    name VARCHAR(100) NOT NULL,
    duration_months INT NOT NULL,
    fees DECIMAL(10,2) NOT NULL,
    teacher_id VARCHAR(25),
    hod_id VARCHAR(25)
);

CREATE TABLE IF NOT EXISTS Student (
    student_id INT PRIMARY KEY,
    name VARCHAR(100) NOT NULL,
    age INT,
    gender VARCHAR(15),
    course_id INT,
    contact VARCHAR(20),
    email VARCHAR(100),
    address VARCHAR(255),
    CONSTRAINT fk_student_course
        FOREIGN KEY (course_id) REFERENCES Course(id)
        ON UPDATE CASCADE ON DELETE RESTRICT
);

CREATE TABLE IF NOT EXISTS CourseSubject (
    subject_id INT NOT NULL,
    course_id INT NOT NULL,
    semester_no INT NOT NULL,
    subject_name VARCHAR(100) NOT NULL,
    faculty_name VARCHAR(100),
    PRIMARY KEY (course_id, semester_no, subject_id),
    CONSTRAINT fk_subject_course
        FOREIGN KEY (course_id) REFERENCES Course(id)
        ON UPDATE CASCADE ON DELETE CASCADE
);

-- Sample employees
INSERT IGNORE INTO Employee (id, name, dept_id, address, post, age, salary, phone) VALUES
(1, 'Satish Kale', 1, 'Panvel', 'Professor', 35, 75000.00, '8997678906'),
(2, 'Kiran Patil', 1, 'Panvel', 'HOD', 42, 90000.00, '9000000007');

-- Sample courses; HOD and teacher IDs are text, not Employee foreign keys
INSERT IGNORE INTO Course (id, name, duration_months, fees, teacher_id, hod_id) VALUES
(101, 'COMPUTER ENGINEERING', 48, 150000.00, 'SCOETEACH1', 'SCOEHOD1'),
(102, 'INFORMATION TECHNOLOGY', 48, 140000.00, 'SCOETEACH2', 'SCOEHOD2'),
(103, 'CSE(AIML)', 48, 240000.00, 'SCOETEACH3', 'SCOEHOD3'),
(104, 'CSE(DS)', 48, 230000.00, 'SCOETEACH4', 'SCOEHOD4'),
(105, 'CIVIL ENGINEERING', 48, 130000.00, 'SCOETEACH5', 'SCOEHOD5');

-- Sample students
INSERT IGNORE INTO Student (student_id, name, age, gender, course_id, contact, email, address) VALUES
(1, 'Amit Sharma', 18, 'Male', 101, '9876543210', 'amit@example.com', 'Panvel'),
(2, 'Neha Patil', 19, 'Female', 102, '9876543211', 'neha@example.com', 'Kalamboli');

-- Sample subject details
INSERT IGNORE INTO CourseSubject (subject_id, course_id, semester_no, subject_name, faculty_name) VALUES
(1, 101, 1, 'Programming in C', 'SCOETEACH1'),
(2, 101, 1, 'Mathematics I', 'SCOETEACH2');

-- Check the created tables and sample data
SHOW TABLES;
SELECT * FROM Employee;
SELECT * FROM Course;
SELECT * FROM Student;
SELECT * FROM CourseSubject;
DELETE FROM Employee
WHERE id IN (6, 7);
