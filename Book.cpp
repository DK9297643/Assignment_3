#include "Book.hpp"
#include <iostream>

using namespace std;

namespace library {

// אתחול המשתנים הסטטיים של המחלקה
int Book::totalBooksCreated = 0;
int Book::currentBookCount = 0;

// בנאי ברירת מחדל
Book::Book() 
    : title("Unknown"), author(Author("Unknown", "Unknown", 0)), isbn(""), pages(0), available(true) {
    totalBooksCreated++;
    currentBookCount++;
}

// בנאי מלא עם אובייקט מחבר
Book::Book(const string& title, const Author& author, const string& isbn, int pages)
    : title(title), author(author), isbn(isbn), pages(pages), available(true) {
    totalBooksCreated++;
    currentBookCount++;
}

// בנאי עמוס המקבל את שם המחבר כמחרוזת (שאר נתוני המחבר מאותחלים כלא ידועים)
Book::Book(const string& title, const string& authorName, const string& isbn, int pages)
    : title(title), author(Author(authorName, "Unknown", 0)), isbn(isbn), pages(pages), available(true) {
    totalBooksCreated++;
    currentBookCount++;
}

// בנאי העתקה
Book::Book(const Book& other)
    : title(other.title), author(other.author), isbn(other.isbn), pages(other.pages), available(other.available) {
    totalBooksCreated++;
    currentBookCount++;
}

// מפרק המחלקה המעדכן רק את מונה הספרים הנוכחי בזיכרון
Book::~Book() {
    currentBookCount--;
}

// החזרת שם המחבר
string Book::getAuthorName() const {
    return author.name;
}

// החזרת קטגוריית הספר לפי מספר העמודים
string Book::getCategory() const {
    if (pages <= 150) return "Short";
    if (pages <= 500) return "Medium";
    return "Long";
}

// עדכון שם המחבר בלבד
void Book::setAuthor(const string& authorName) {
    author.name = authorName;
}

// עדכון אובייקט המחבר המלא
void Book::setAuthor(const Author& newAuthor) {
    author = newAuthor;
}

// הדפסת נתוני הספר בפורמט המבוקש ב-main
void Book::print(ostream& os) const {
    os << title << " by " << author.name << " | " << isbn << " | " << pages << " pages | " 
       << (available ? "Available" : "Borrowed");
}

// פונקציית חברות להשוואת כמות עמודים בין שני ספרים
bool compareByPages(const Book& b1, const Book& b2) {
    return b1.pages > b2.pages;
}

// פונקציית חברות לבדיקה האם לשני ספרים יש את אותו המחבר
bool haveSameAuthor(const Book& b1, const Book& b2) {
    return b1.author.name == b2.author.name;
}

} // namespace library