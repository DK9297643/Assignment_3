#ifndef LIBRARY_CARD_HPP
#define LIBRARY_CARD_HPP

#include "Book.hpp"
#include <string>
#include <iostream>

namespace library {

class LibraryCard {
private:
    std::string memberName; // שם חבר הספרייה
    std::string cardId;     // מזהה הכרטיס
    Book** books;           // מערך דינמי של מצביעים לספרים מושאלים
    int borrowCount;        // כמות הספרים המושאלים כרגע
    int capacity;           // קיבולת המערך המקסימלית

    static int totalCardsIssued; // מונה סטטי של כרטיסים שנוצרו אי פעם

public:
    // בנאי עם פרמטרים וערך ברירת מחדל לקיבולת המערך
    LibraryCard(const std::string& memberName, const std::string& cardId, int capacity = 10);

    // בנאי העתקה לביצוע העתקה עמוקה של מערך המצביעים
    LibraryCard(const LibraryCard& other);

    // מפרק המחלקה המשחרר את המערך הדינמי מהזיכרון
    ~LibraryCard();

    // אופרטור השמה לניהול נכון של הזיכרון בהעתקות
    LibraryCard& operator=(const LibraryCard& other);

    
    void clear();
    friend bool compareByBorrowCount(const LibraryCard& c1, const LibraryCard& c2);
    // פונקציות לניהול השאלת והחזרת ספרים
    void borrowBook(Book& book);
    void returnBook(int index);

    // מתודות לקבלת ועדכון נתונים הממומשות כאינליין
    std::string getMemberName() const { return memberName; }
    void setMemberName(const std::string& name) { memberName = name; }
    int getBorrowCount() const { return borrowCount; }
    int getCapacity() const { return capacity; }

    // מתודות הממומשות בקובץ המקור
    int getTotalBorrowedPages() const;
    void print(std::ostream& os) const;

    // מתודה סטטית לקבלת מונה הכרטיסים הכללי
    static int getTotalCardsIssued() { return totalCardsIssued; }
};

} // namespace library

#endif // LIBRARY_CARD_HPP