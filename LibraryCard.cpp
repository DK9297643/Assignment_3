#include "LibraryCard.hpp"
#include <iostream>

using namespace std;

namespace library {

// אתחול המשתנה הסטטי של כמות הכרטיסים שנוצרו אי פעם
int LibraryCard::totalCardsIssued = 0;

// בנאי עם פרמטרים המקצה את המערך הדינמי ומעלה את מונה הכרטיסים הכללי
LibraryCard::LibraryCard(const string& memberName, const string& cardId, int capacity)
    : memberName(memberName), cardId(cardId), borrowCount(0), capacity(capacity) {
books = new Book*[static_cast<size_t>(capacity)];
    totalCardsIssued++;
}

// בנאי העתקה המבצע העתקה עמוקה של מערך המצביעים לכרטיס החדש
LibraryCard::LibraryCard(const LibraryCard& other)
    : memberName(other.memberName), cardId(other.cardId), borrowCount(other.borrowCount), capacity(other.capacity) {
   books = new Book*[static_cast<size_t>(capacity)];
    for (int i = 0; i < borrowCount; i++) {
        books[i] = other.books[i];
    }
    totalCardsIssued++;
}

// מפרק המחלקה המשחרר את המערך הדינמי של המצביעים כדי למנוע דליפות זיכרון
LibraryCard::~LibraryCard() {
    delete[] books;
}

// אופרטור השמה המגן מפני העתקה עצמית ומנהל מחדש את הקצאת הזיכרון
LibraryCard& LibraryCard::operator=(const LibraryCard& other) {
    if (this != &other) {
        delete[] books; // ניקוי המערך הישן
        memberName = other.memberName;
        cardId = other.cardId;
        borrowCount = other.borrowCount;
        capacity = other.capacity;
       books = new Book*[static_cast<size_t>(capacity)];
        for (int i = 0; i < borrowCount; i++) {
            books[i] = other.books[i];
        }
    }
    return *this;
}

// הוספת ספר למערך והגדלתו דינמית פי 2 במידת הצורך במידה והקיבולת מלאה
void LibraryCard::borrowBook(Book& book) {
    if (borrowCount >= capacity) {
        int newCapacity = capacity == 0 ? 1 : capacity * 2;
      Book** newBooks = new Book*[static_cast<size_t>(newCapacity)];
        for (int i = 0; i < borrowCount; i++) {
            newBooks[i] = books[i];
        }
        delete[] books;
        books = newBooks;
        capacity = newCapacity;
    }
    books[borrowCount++] = &book; // שמירת כתובת הספר במערך המצביעים
}

// החזרת ספר לפי אינדקס והזזת שאר איברי המערך שמאלה כדי לשמור על רצף
void LibraryCard::returnBook(int index) {
    if (index >= 0 && index < borrowCount) {
        for (int i = index; i < borrowCount - 1; i++) {
            books[i] = books[i + 1];
        }
        borrowCount--;
    }
}

// חישוב וסכימה של סך כל העמודים בכל הספרים המושאלים בכרטיס זה
int LibraryCard::getTotalBorrowedPages() const {
    int totalPages = 0;
    for (int i = 0; i < borrowCount; i++) {
        totalPages += books[i]->getPages();
    }
    return totalPages;
}

// הדפסת פרטי הכרטיס ורשימת כל הספרים המושאלים שבו באמצעות מתודת ההדפסה של הספר
void LibraryCard::print(ostream& os) const {
    os << "Library Card for " << memberName << " (ID: " << cardId << ")\n";
    os << "Borrowed Books (" << borrowCount << "/" << capacity << "):";
    for (int i = 0; i < borrowCount; i++) {
        os << "\n  [" << i << "] ";
        books[i]->print(os);
    }
}
// לנקות את כל הספרים מהכרטיס על ידי איפוס המונה
void LibraryCard::clear() {
    borrowCount = 0;
}

// פונקציית חברות שמחזירה אמת אם בכרטיס הראשון יש יותר ספרים מושאלים מהשני
bool compareByBorrowCount(const LibraryCard& c1, const LibraryCard& c2) {
    return c1.borrowCount > c2.borrowCount;
}
} // namespace library