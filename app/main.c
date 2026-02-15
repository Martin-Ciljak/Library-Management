#include <stdio.h>
#include "sqlite3.h"
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <windows.h>
#include <locale.h>
#include <time.h>

enum ERR
{
    OK,
    EXC
};

typedef struct
{
    int id;
    char name[256];
    bool isAdmin;
} User;

typedef struct
{
    int id;
    char title[256];
    char author[256];
    char isbn[16];
    int publised;
    char lang[3];
} Book;

sqlite3 *setupDB();

enum ERR addBook(sqlite3 *db);
enum ERR listBooks(sqlite3 *db);
enum ERR listUsers(sqlite3 *db);
enum ERR removeBook(sqlite3 *db);
enum ERR borrowBook(sqlite3 *db);
enum ERR returnBook(sqlite3 *db);
User getUser(sqlite3 *db, char name[256], char password[256]);

void admin(sqlite3 *db, User admin);
void userMenu(sqlite3 *db, User user);
void menu(sqlite3 *db);

int main(int argc, char const *argv[])
{
    setlocale(LC_ALL, ".UTF-8"); // <-- ADD THIS

    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    sqlite3 *db = setupDB();
    if (!db)
    {
        return 1;
    }
    menu(db);
    sqlite3_close(db);
    return 0;
}

sqlite3 *setupDB()
{
    sqlite3 *db;
    int rc = sqlite3_open("library.db", &db);

    if (rc != SQLITE_OK)
    {
        fprintf(stderr, "Cannot open database %s\n", sqlite3_errmsg(db));
        return NULL;
    }

    return db;
}

void adminMenu(sqlite3 *db, User admin)
{
    printf("----------------------------------\n");
    printf("       A D M I N  P A N E L       \n");
    printf("----------------------------------\n");

    char input = '\0';
    while (true)
    {
        printf("\nWelcome %s\n", admin.name);
        printf("What wou;d you like to do?\n");
        printf("[A]dd book\n[L]ist books\nList [U]sers\n[D]elete book\n[B]orrow book to an user\n[R]eturn book\n[Q]uit\n\t> ");
        input = getchar();
        while (getchar() != '\n')
            ;
        printf("\n");

        enum ERR err;
        switch (input)
        {
        case 'A':
        case 'a':
            err = addBook(db);
            break;
        case 'L':
        case 'l':
            err = listBooks(db);
            break;
        case 'U':
        case 'u':
            err = listUsers(db);
            break;
        case 'D':
        case 'd':
            err = removeBook(db);
            break;
        case 'B':
        case 'b':
            err = borrowBook(db);
            break;
        case 'R':
        case 'r':
            err = returnBook(db);
            break;
        case 'Q':
        case 'q':
            printf("Quitting\n");
            return;
            break;
        default:
            break;
        }
        if (err == EXC)
            return;
    }
}
void userMenu(sqlite3 *db, User user)
{
    printf("----------------------------------\n");
    printf("        U S E R  P A N E L        \n");
    printf("----------------------------------\n");

    char input = '\0';
    while (true)
    {
        printf("\nWelcome %s\n", user.name);
        printf("What wou;d you like to do?\n");
        printf("[B]rowse books\n[Q]uit\n\t> ");
        input = getchar();
        while (getchar() != '\n')
            ;
        printf("\n");

        enum ERR err;
        switch (input)
        {
        case 'B':
        case 'b':
            err = listBooks(db);
            break;
        case 'S':
        case 's':
            err = userBorrowedBooks(db, user);
            break;
        case 'Q':
        case 'q':
            printf("Quitting\n");
            return;
            break;
        default:
            break;
        }
        if (err == EXC)
            return;
    }
}
void menu(sqlite3 *db)
{
    char username[256];
    char password[256];
    User user = {0};
    int userId = 0;

    printf("----------------------------------\n");
    printf("L I B R A R Y  M A N A G E M E N T\n");
    printf("----------------------------------\n");

    while (userId < 1)
    {

        printf("\nPlease log in!\n");
        printf("If you don't have an acount regiter at your local library...\n");

        printf("\nInput name:\n");
        printf("\t> ");
        fgets(username, sizeof(username), stdin);
        username[strcspn(username, "\n")] = '\0';

        printf("Input password:\n");
        printf("\t> ");
        fgets(password, sizeof(password), stdin);
        password[strcspn(password, "\n")] = '\0';

        user = getUser(db, username, password);
        userId = user.id;
    }

    if (user.isAdmin)
    {
        adminMenu(db, user);
    }
    else
    {
        userMenu(db, user);
    }
}

User getUser(sqlite3 *db, char name[256], char password[256])
{
    sqlite3_stmt *stmt = NULL;
    const char *sql =
        "SELECT Id, Name, isAdmin FROM Users "
        "WHERE Name = ? AND Password = ?;";
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK)
    {
        fprintf(stderr, "Prepare failed: %s\n", sqlite3_errmsg(db));
        User nullUser = {-2, "", false};
        return nullUser;
    }
    sqlite3_bind_text(stmt, 1, name, -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, password, -1, SQLITE_TRANSIENT);

    rc = sqlite3_step(stmt);
    int exists = (rc == SQLITE_ROW);

    if (!exists)
    {
        printf("Wrong username or password!\n");
        sqlite3_finalize(stmt);
        User nullUser = {-1, "", false};
        return nullUser;
    }
    User user;
    user.id = sqlite3_column_int(stmt, 0);
    user.isAdmin = sqlite3_column_int(stmt, 2);
    const char *username = sqlite3_column_text(stmt, 1);
    strncpy(user.name, (const char *)username, sizeof(user.name));
    user.name[sizeof(user.name) - 1] = '\0';

    sqlite3_finalize(stmt);

    return user;
}

enum ERR addBook(sqlite3 *db)
{
    char bookTitle[128];
    char author[128];
    char isbn[128];
    char sYear[128];
    int year;
    char lang[3];

    printf("\tEnter book title: ");
    fgets(bookTitle, sizeof(bookTitle), stdin);
    bookTitle[strcspn(bookTitle, "\n")] = '\0';

    printf("\tEnter author's name: ");
    fgets(author, sizeof(author), stdin);
    author[strcspn(author, "\n")] = '\0';

    printf("\tEnter ISBN: ");
    fgets(isbn, sizeof(isbn), stdin);
    isbn[strcspn(isbn, "\n")] = '\0';

    printf("\tEnter year of publishing: ");
    fgets(sYear, sizeof(sYear), stdin);
    year = atoi(sYear);

    printf("\tEnter language: ");
    fgets(lang, sizeof(lang), stdin);
    lang[strcspn(lang, "\n")] = '\0';

    const char *sql =
        "INSERT INTO Books (Title, Author, ISBN, Published, Language) "
        "VALUES (?, ?, ?, ?, ?)";

    sqlite3_stmt *stmt;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK)
    {
        fprintf(stderr, "Failed to prepare statement: %s\n", sqlite3_errmsg(db));
        return EXC;
    }

    sqlite3_bind_text(stmt, 1, bookTitle, -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, author, -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, isbn, -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 4, year);
    sqlite3_bind_text(stmt, 5, lang, -1, SQLITE_TRANSIENT);

    if (sqlite3_step(stmt) != SQLITE_DONE)
    {
        fprintf(stderr, "Execution failed: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        return EXC;
    }

    sqlite3_finalize(stmt);
    return OK;
}

enum ERR listBooks(sqlite3 *db)
{
    sqlite3_stmt *stmt;
    const char *sql = "select * from Books";

    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK)
    {
        fprintf(stderr, "Could list Books: %s\n", sqlite3_errmsg(db));
        return ERROR;
    }

    printf("%-5s%-35s%-35s%-25s%-25s%s\n", "Id", "Title", "Author", "ISBN", "Published", "Language");
    printf("---------------------------------------------------------------------------------------------------------------------------------\n");

    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW)
    {
        int id = sqlite3_column_int(stmt, 0);
        const char *title = sqlite3_column_text(stmt, 1);
        const char *author = sqlite3_column_text(stmt, 2);
        const char *isbn = sqlite3_column_text(stmt, 3);
        int published = sqlite3_column_int(stmt, 4);
        const char *lang = sqlite3_column_text(stmt, 5);

        printf("%-5d%-35s%-35s%-25s%-25d%s\n", id, title, author, isbn, published, lang);
        printf("---------------------------------------------------------------------------------------------------------------------------------\n");
    }

    sqlite3_finalize(stmt);

    return OK;
}

enum ERR removeBook(sqlite3 *db)
{
    char sId[16];
    int id;
    printf("\tEnter id of the book to delete: ");
    fgets(sId, sizeof(sId), stdin);
    id = atoi(sId);

    const char *sql =
        "DELETE FROM Books where id = ? ";

    sqlite3_stmt *stmt;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK)
    {
        fprintf(stderr, "Failed to prepare statement: %s\n", sqlite3_errmsg(db));
        return ERROR;
    }

    sqlite3_bind_int(stmt, 1, id);

    if (sqlite3_step(stmt) != SQLITE_DONE)
    {
        fprintf(stderr, "Execution failed: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        return EXC;
    }

    sqlite3_finalize(stmt);
    printf("Book deleted!\n");
    return OK;
}
enum ERR listUsers(sqlite3 *db)
{
    sqlite3_stmt *stmt;
    const char *sql = "select * from Users";

    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK)
    {
        fprintf(stderr, "Could list Users: %s\n", sqlite3_errmsg(db));
        return EXC;
    }

    printf("%-5s%-35s%s\n", "Id", "Name", "Is Admin");
    printf("-----------------------------------------------------------\n");

    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW)
    {
        int id = sqlite3_column_int(stmt, 0);
        const char *name = sqlite3_column_text(stmt, 1);
        int iIsAdmin = sqlite3_column_int(stmt, 3);
        const char *isAdmin = (iIsAdmin) ? "Admin" : "Not an Admin";

        printf("%-5d%-35s%s\n", id, name, isAdmin);
        printf("-----------------------------------------------------------\n");
    }

    sqlite3_finalize(stmt);

    return OK;
}
enum ERR borrowBook(sqlite3 *db)
{
    char sBookId[16];
    char sUserId[16];
    char date[100];
    int bookId;
    int userId;

    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(date, sizeof(date), "%d-%m-%Y %H:%M:%S", t);

    printf("\tEnter book id: ");
    fgets(sBookId, sizeof(sBookId), stdin);
    bookId = atoi(sBookId);

    printf("\tEnter user id: ");
    fgets(sUserId, sizeof(sUserId), stdin);
    userId = atoi(sUserId);

    const char *sql =
        "INSERT INTO BorrowLog (UserId, BookId, Type, Date) "
        "VALUES (?, ?, 'borrow', ?)";

    sqlite3_stmt *stmt;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK)
    {
        fprintf(stderr, "Failed to prepare statement: %s\n", sqlite3_errmsg(db));
        return EXC;
    }

    sqlite3_bind_int(stmt, 1, userId);
    sqlite3_bind_int(stmt, 2, bookId);
    sqlite3_bind_text(stmt, 3, date, -1, SQLITE_TRANSIENT);

    if (sqlite3_step(stmt) != SQLITE_DONE)
    {
        fprintf(stderr, "Execution failed: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        return EXC;
    }

    sqlite3_finalize(stmt);
    printf("Done");
    return OK;
}
enum ERR returnBook(sqlite3 *db)
{
    char sBookId[16];
    char sUserId[16];
    char date[100];
    int bookId;
    int userId;

    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(date, sizeof(date), "%d-%m-%Y %H:%M:%S", t);

    printf("\tEnter book id: ");
    fgets(sBookId, sizeof(sBookId), stdin);
    bookId = atoi(sBookId);

    printf("\tEnter user id: ");
    fgets(sUserId, sizeof(sUserId), stdin);
    userId = atoi(sUserId);

    const char *sql =
        "INSERT INTO BorrowLog (UserId, BookId, Type, Date) "
        "VALUES (?, ?, 'return', ?)";

    sqlite3_stmt *stmt;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK)
    {
        fprintf(stderr, "Failed to prepare statement: %s\n", sqlite3_errmsg(db));
        return EXC;
    }

    sqlite3_bind_int(stmt, 1, userId);
    sqlite3_bind_int(stmt, 2, bookId);
    sqlite3_bind_text(stmt, 3, date, -1, SQLITE_TRANSIENT);

    if (sqlite3_step(stmt) != SQLITE_DONE)
    {
        fprintf(stderr, "Execution failed: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        return EXC;
    }

    sqlite3_finalize(stmt);
    printf("Done");
    return OK;
}
