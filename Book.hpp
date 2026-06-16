#ifndef BOOK_HPP
#define BOOK_HPP

#include <string>
#include <iostream>

namespace library {

// מבנה המייצג מחבר
struct Author {
    std::string name;
    std::string country;
    int birthYear;

    // בנאי ברירת מחדל לנתוני מחבר
    Author() : name("Unknown"), country("Unknown"), birthYear(0) {}

    // בנאי עם פרמטרים לייצוג מחבר
    Author(std::string n, std::string c, int b) : name(n), country(c), birthYear(b) {}
};

class Book {
private:
    std::string title;
    Author author;
    std::string isbn;
    int pages;
    bool available;

    static int totalBooksCreated; // מונה כללי של ספרים שנוצרו אי פעם
    static int currentBookCount;  // מונה של ספרים שקיימים כרגע בזיכרון

public:
    // בנאי ברירת מחדל
    Book();

    // בנאי מלא עם אובייקט מחבר
    Book(const std::string& title, const Author& author, const std::string& isbn, int pages);

    // בנאי עמוס המקבל רק את שם המחבר כמחרוזת
    Book(const std::string& title, const std::string& authorName, const std::string& isbn, int pages);

    // בנאי העתקה
    Book(const Book& other);

    // מפרק המחלקה
    ~Book();

    // מתודות לקבלת נתונים הממומשות כאינליין לשיפור ביצועים
    std::string getTitle() const { return title; }
    int getPages() const { return pages; }
    bool isLargeBook() const { return pages > 500; }

    // מתודות לקבלת שם המחבר וקטגוריה הממומשות בקובץ המקור
    std::string getAuthorName() const;
    std::string getCategory() const;

    // עומס יתר של מתודות לעדכון נתוני מחבר
    void setAuthor(const std::string& authorName);
    void setAuthor(const Author& newAuthor);

    // החזרת הפניות לאובייקט המחבר הפנימי
    Author& getAuthorReference() { return author; }
    const Author& getAuthor() const { return author; }

    // מתודה להדפסת נתוני הספר לזרם הפלט
    void print(std::ostream& os) const;

    // מתודות סטטיות לניהול מונעי הזיכרון
    static int getTotalBooksCreated() { return totalBooksCreated; }
    static int getCurrentBookCount() { return currentBookCount; }

    // פונקציות חברות להשוואת ספרים
    friend bool compareByPages(const Book& b1, const Book& b2);
    friend bool haveSameAuthor(const Book& b1, const Book& b2);
};

} // namespace library

#endif // BOOK_HPP