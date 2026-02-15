CREATE TABLE Books (
    Id INTEGER PRIMARY KEY NOT NULL,
    Title TEXT NOT NULL,
    Author TEXT NOT NULL,
    ISBN TEXT NOT NULL,
    Published INTEGER NOT NULL,
    Language TEXT NOT NULL
);

CREATE TABLE Users (
    Id INTEGER PRIMARY KEY NOT NULL,
    Name TEXT UNIQUE NOT NULL,
    Password TEXT NOT NULL,
    isAdmin INTEGER NOT NULL
);

CREATE TABLE BorrowLog (
    Id INTEGER PRIMARY KEY NOT NULL,
    UserId INTEGER NOT NULL,
    BookId INTEGER NOT NULL,
    Type TEXT NOT NULL,
    Date TEXT NOT NULL,
    FOREIGN KEY(UserId) REFERENCES Users(Id),
    FOREIGN KEY(BookId) REFERENCES Books(Id)
);
-- Books
INSERT INTO Books VALUES(
    NULL, 
    'The Way of Kings: Part one', 
    'Brandon Sanderson', 
    '9780575097360',
    2011,
    'SK'
);
INSERT INTO Books VALUES(
    NULL, 
    'Harry Potter a Dary smrti', 
    'J.K. Rowling', 
    '9788055194738',
    2024,
    'SK'
);
INSERT INTO Books VALUES(
    NULL, 
    'Mistborn: Hrdina vekov', 
    'Brandon Sanderson', 
    '9788057504153',
    2026,
    'SK'
);

INSERT INTO Users VALUES(
    NULL,
    'Martin Čiljak',
    'password',
    1
);

INSERT INTO Users VALUES(
    NULL,
    'Yaroslava Zamrii',
    'kimdokja',
    0
);