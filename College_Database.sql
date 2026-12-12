-- COLLEGE MANAGEMENT SYSTEM DATABASE
-- Final agreed columns:
-- Employee: email
-- Course: duration_years, faculty_id
-- CourseSubject: faculty_id
-- Programming in C belongs to Course ID 103.
-- This script does not DROP tables or delete existing records.

CREATE DATABASE IF NOT EXISTS college;
USE college;

CREATE TABLE IF NOT EXISTS Employee (
    id INT PRIMARY KEY,
    name VARCHAR(100) NOT NULL,
    dept_id INT,
    address VARCHAR(255),
    post VARCHAR(100),
    age INT,
    email VARCHAR(100),
    phone VARCHAR(20)
);

CREATE TABLE IF NOT EXISTS Course (
    id INT PRIMARY KEY,
    name VARCHAR(100) NOT NULL,
    duration_years INT NOT NULL,
    fees DECIMAL(10,2) NOT NULL,
    faculty_id VARCHAR(25),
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
    faculty_id VARCHAR(100),
    PRIMARY KEY (course_id, semester_no, subject_id),
    CONSTRAINT fk_subject_course
        FOREIGN KEY (course_id) REFERENCES Course(id)
        ON UPDATE CASCADE ON DELETE CASCADE
);

INSERT IGNORE INTO Employee
(id, name, dept_id, address, post, age, email, phone)
VALUES
(1, 'Satish Kale', 1, 'Panvel', 'Professor', 35, 'satish.kale@gmail.com', '8997678906'),
(2, 'Kiran Patil', 1, 'Panvel', 'HOD', 42, 'kiran.patil@gmail.com', '9000000007');

-- Clear old numeric salary values accidentally carried into email.
UPDATE Employee
SET email = NULL
WHERE email REGEXP '^[0-9]+([.][0-9]+)?$';

UPDATE Employee SET email = 'satish.kale@gmail.com' WHERE id = 1;
UPDATE Employee SET email = 'kiran.patil@gmail.com' WHERE id = 2;

INSERT IGNORE INTO Course
(id, name, duration_years, fees, faculty_id, hod_id)
VALUES
(101, 'COMPUTER ENGINEERING', 4, 150000.00, 'F101', 'HOD1'),
(102, 'INFORMATION TECHNOLOGY', 4, 140000.00, 'F102', 'HOD2'),
(103, 'CSE(AIML)', 4, 240000.00, 'F103', 'HOD3'),
(104, 'CSE(DS)', 4, 230000.00, 'F104', 'HOD4'),
(105, 'CIVIL ENGINEERING', 4, 130000.00, 'F105', 'HOD5');

INSERT IGNORE INTO Student
(student_id, name, age, gender, course_id, contact, email, address)
VALUES
(1, 'Amit Sharma', 18, 'Male', 101, '9876543210', 'amit@gmail.com', 'Panvel'),
(2, 'Neha Patil', 19, 'Female', 102, '9876543211', 'neha.patil@gmail.com', 'Kalamboli');

-- Programming in C is assigned to Course ID 103.
-- Move an existing matching row if it was previously under 101.

INSERT IGNORE INTO CourseSubject
(subject_id, course_id, semester_no, subject_name, faculty_id)
VALUES
(1, 103, 1, 'Programming in C', 'F101'),
(2, 101, 1, 'Mathematics I', 'F102');

SHOW TABLES;
SELECT * FROM Employee;
SELECT * FROM Course;
SELECT * FROM Student;
SELECT * FROM CourseSubject;
DELETE FROM CourseSubject
WHERE course_id = 101;
SELECT * FROM CourseSubject;


DESCRIBE Employee;
DESCRIBE Course;
DESCRIBE Student;
DESCRIBE CourseSubject;
